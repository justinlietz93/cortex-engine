use alloc::vec::Vec;
use core::cmp::Ordering;

use orthad_arithmetic::{BigNat, GaussianRational};

use crate::canonical::{
    canonical_bytes, canonical_fingerprint, canonical_fingerprint_in,
};
use crate::{
    CoreError, EmissionReason, Primitive, PrimitiveWord, ProvisionedResource,
    TickWorkspace,
};
#[cfg(test)]
use crate::CandidateStage;

#[derive(Debug, Eq, PartialEq)]
pub struct PrimitiveState {
    pub(crate) a: BigNat,
    pub(crate) u: BigNat,
    pub(crate) v: BigNat,
    pub(crate) quarter_turns: BigNat,
    pub(crate) k: BigNat,
    pub(crate) j: BigNat,
    pub(crate) word: PrimitiveWord,
}

struct Emission {
    primitive: Primitive,
    reason: EmissionReason,
    next_u: BigNat,
    next_v: BigNat,
}

impl PrimitiveState {
    pub(crate) fn initial() -> Result<Self, CoreError> {
        Ok(Self {
            a: BigNat::zero(),
            u: BigNat::try_from_u64(1)?,
            v: BigNat::try_from_u64(1)?,
            quarter_turns: BigNat::zero(),
            k: BigNat::zero(),
            j: BigNat::try_from_u64(1)?,
            word: PrimitiveWord::empty(),
        })
    }

    pub(crate) fn from_snapshot(
        a: BigNat,
        u: BigNat,
        v: BigNat,
        quarter_turns: BigNat,
        k: BigNat,
        j: BigNat,
        word: PrimitiveWord,
    ) -> Result<Self, CoreError> {
        let state = Self {
            a,
            u,
            v,
            quarter_turns,
            k,
            j,
            word,
        };
        state.validate()?;
        Ok(state)
    }

    #[must_use]
    pub const fn a(&self) -> &BigNat {
        &self.a
    }

    #[must_use]
    pub const fn u(&self) -> &BigNat {
        &self.u
    }

    #[must_use]
    pub const fn v(&self) -> &BigNat {
        &self.v
    }

    #[must_use]
    pub const fn quarter_turns(&self) -> &BigNat {
        &self.quarter_turns
    }

    #[must_use]
    pub const fn k(&self) -> &BigNat {
        &self.k
    }

    #[must_use]
    pub const fn j(&self) -> &BigNat {
        &self.j
    }

    #[must_use]
    pub const fn word(&self) -> &PrimitiveWord {
        &self.word
    }

    pub(crate) fn try_clone(&self) -> Result<Self, CoreError> {
        Ok(Self {
            a: self.a.try_clone()?,
            u: self.u.try_clone()?,
            v: self.v.try_clone()?,
            quarter_turns: self.quarter_turns.try_clone()?,
            k: self.k.try_clone()?,
            j: self.j.try_clone()?,
            word: self.word.try_clone()?,
        })
    }

    pub(crate) fn phase_positions(&self) -> Result<BigNat, CoreError> {
        let shift = self.a.try_to_usize()?;
        Ok(BigNat::try_from_u64(6)?.try_shl_bits(shift)?)
    }

    fn capacity_exponent(&self) -> Result<BigNat, CoreError> {
        if self.j == BigNat::try_from_u64(1)? {
            BigNat::try_from_u64(1).map_err(Into::into)
        } else if self.j == BigNat::try_from_u64(2)? {
            BigNat::try_from_u64(2).map_err(Into::into)
        } else {
            Ok(self.j.try_shl_bits(1)?)
        }
    }

    fn self_emit(&self) -> Result<Emission, CoreError> {
        self.validate()?;
        let phase_positions = self.phase_positions()?;
        let terminal_k = phase_positions.try_sub(&BigNat::try_from_u64(1)?)?;
        let terminal = self.k == terminal_k;
        let exponent = self.capacity_exponent()?;
        let current_product = self.u.try_mul(&self.v)?;

        if terminal {
            if current_product.cmp_power_of_two(&exponent) == Ordering::Less {
                return Ok(Emission {
                    primitive: Primitive::B,
                    reason: EmissionReason::BFinalCrossing,
                    next_u: self.v.try_clone()?,
                    next_v: self.u.try_add(&self.v)?,
                });
            }
            return Ok(Emission {
                primitive: Primitive::L,
                reason: EmissionReason::LDomainSaturated,
                next_u: self.u.try_clone()?,
                next_v: self.v.try_clone()?,
            });
        }

        if current_product.cmp_power_of_two(&exponent) != Ordering::Less {
            return Ok(Emission {
                primitive: Primitive::Q,
                reason: EmissionReason::QBBlockedPositionAvailable,
                next_u: self.u.try_clone()?,
                next_v: self.v.try_clone()?,
            });
        }

        let next_u = self.v.try_clone()?;
        let next_v = self.u.try_add(&self.v)?;
        let candidate_product = next_u.try_mul(&next_v)?;
        if candidate_product.cmp_power_of_two(&exponent) != Ordering::Greater {
            Ok(Emission {
                primitive: Primitive::B,
                reason: EmissionReason::BNextWithinCapacity,
                next_u,
                next_v,
            })
        } else {
            Ok(Emission {
                primitive: Primitive::Q,
                reason: EmissionReason::QBBlockedPositionAvailable,
                next_u,
                next_v,
            })
        }
    }

    fn candidate(&self, emission: &Emission) -> Result<Self, CoreError> {
        let mut candidate = self.try_clone()?;
        match emission.primitive {
            Primitive::B => {
                candidate.u = emission.next_u.try_clone()?;
                candidate.v = emission.next_v.try_clone()?;
            }
            Primitive::Q => {
                candidate.quarter_turns = self.quarter_turns.try_add_u64(1)?;
                candidate.k = self.k.try_add_u64(1)?;
                candidate.j = self.j.try_add_u64(1)?;
            }
            Primitive::L => {
                candidate.a = self.a.try_add_u64(1)?;
                candidate.k = BigNat::zero();
                let phase_positions = BigNat::try_from_u64(6)?
                    .try_shl_bits(candidate.a.try_to_usize()?)?;
                candidate.j = phase_positions.try_sub(&BigNat::try_from_u64(5)?)?;
            }
        }
        candidate.word = self.word.try_appended(emission.primitive)?;
        candidate.validate()?;
        Ok(candidate)
    }

    #[cfg(test)]
    pub(crate) fn self_emitted_tick(
        &self,
    ) -> Result<(Self, Primitive, EmissionReason), CoreError> {
        let emission = self.self_emit()?;
        let next = self.candidate(&emission)?;
        Ok((next, emission.primitive, emission.reason))
    }

    fn validate(&self) -> Result<(), CoreError> {
        if self.u.is_zero() || self.u > self.v {
            return Err(CoreError::InvalidState("pair must satisfy 1 <= u <= v"));
        }
        self.word.validate()?;
        let positions = self.phase_positions()?;
        if self.k >= positions {
            return Err(CoreError::InvalidState("k lies outside its domain"));
        }
        let expected_j = positions
            .try_sub(&BigNat::try_from_u64(5)?)?
            .try_add(&self.k)?;
        if self.j != expected_j {
            return Err(CoreError::InvalidState("j does not match A and k"));
        }
        Ok(())
    }
}

#[derive(Debug, Eq, PartialEq)]
pub struct AxisRelation {
    points: Vec<GaussianRational>,
}

impl AxisRelation {
    fn initial() -> Result<Self, CoreError> {
        let mut points = Vec::new();
        points
            .try_reserve_exact(2)
            .map_err(|_| CoreError::Allocation)?;
        points.push(GaussianRational::try_zero()?);
        points.push(GaussianRational::try_one()?);
        Ok(Self { points })
    }

    pub(crate) fn from_snapshot(points: Vec<GaussianRational>) -> Result<Self, CoreError> {
        let relation = Self { points };
        relation.validate()?;
        Ok(relation)
    }

    #[must_use]
    pub fn point_count(&self) -> usize {
        self.points.len()
    }

    #[must_use]
    pub fn point(&self, index: usize) -> Option<&GaussianRational> {
        self.points.get(index)
    }

    fn try_clone(&self) -> Result<Self, CoreError> {
        let mut points = Vec::new();
        points
            .try_reserve_exact(self.points.len())
            .map_err(|_| CoreError::Allocation)?;
        for point in &self.points {
            points.push(point.try_clone()?);
        }
        Ok(Self { points })
    }

    fn candidate_b(&self, u: &BigNat, v: &BigNat) -> Result<Self, CoreError> {
        self.validate()?;
        let denominator = u.try_add(v)?;
        let new_point = self.points[1].try_mul_ratio(u, &denominator)?;
        if self.points.contains(&new_point) {
            return Err(CoreError::InvalidState("B did not create a new determination"));
        }
        let next_len = self
            .points
            .len()
            .checked_add(1)
            .ok_or(CoreError::SizeOverflow)?;
        let mut points = Vec::new();
        points
            .try_reserve_exact(next_len)
            .map_err(|_| CoreError::Allocation)?;
        points.push(self.points[0].try_clone()?);
        points.push(new_point);
        for point in &self.points[1..] {
            points.push(point.try_clone()?);
        }
        Ok(Self { points })
    }

    fn candidate_q(&self) -> Result<Self, CoreError> {
        self.validate()?;
        let mut points = Vec::new();
        points
            .try_reserve_exact(self.points.len())
            .map_err(|_| CoreError::Allocation)?;
        for point in &self.points {
            points.push(point.try_mul_i()?);
        }
        Ok(Self { points })
    }

    fn validate(&self) -> Result<(), CoreError> {
        if self.points.len() < 2 || !self.points[0].is_zero() {
            return Err(CoreError::InvalidState("axis must begin at zero and contain two points"));
        }
        for left in 0..self.points.len() {
            for right in left + 1..self.points.len() {
                if self.points[left] == self.points[right] {
                    return Err(CoreError::InvalidState("axis contains duplicate points"));
                }
            }
        }
        Ok(())
    }
}

#[derive(Debug, Eq, PartialEq)]
pub struct Hierarchy {
    completed: Vec<AxisRelation>,
    active: AxisRelation,
}

impl Hierarchy {
    fn initial() -> Result<Self, CoreError> {
        Ok(Self {
            completed: Vec::new(),
            active: AxisRelation::initial()?,
        })
    }

    pub(crate) fn from_snapshot(
        completed: Vec<AxisRelation>,
        active: AxisRelation,
    ) -> Result<Self, CoreError> {
        let hierarchy = Self { completed, active };
        hierarchy.validate()?;
        Ok(hierarchy)
    }

    #[must_use]
    pub fn completed_count(&self) -> usize {
        self.completed.len()
    }

    #[must_use]
    pub const fn active(&self) -> &AxisRelation {
        &self.active
    }

    #[must_use]
    pub fn layer(&self, index: usize) -> Option<&AxisRelation> {
        if index < self.completed.len() {
            self.completed.get(index)
        } else if index == self.completed.len() {
            Some(&self.active)
        } else {
            None
        }
    }

    pub(crate) fn layers(&self) -> impl Iterator<Item = &AxisRelation> {
        self.completed.iter().chain(core::iter::once(&self.active))
    }

    fn try_clone_completed(&self) -> Result<Vec<AxisRelation>, CoreError> {
        let mut completed = Vec::new();
        completed
            .try_reserve_exact(self.completed.len())
            .map_err(|_| CoreError::Allocation)?;
        for layer in &self.completed {
            completed.push(layer.try_clone()?);
        }
        Ok(completed)
    }

    fn candidate(&self, xi: &PrimitiveState, primitive: Primitive) -> Result<Self, CoreError> {
        match primitive {
            Primitive::B => Ok(Self {
                completed: self.try_clone_completed()?,
                active: self.active.candidate_b(&xi.u, &xi.v)?,
            }),
            Primitive::Q => Ok(Self {
                completed: self.try_clone_completed()?,
                active: self.active.candidate_q()?,
            }),
            Primitive::L => {
                let next_len = self
                    .completed
                    .len()
                    .checked_add(1)
                    .ok_or(CoreError::SizeOverflow)?;
                let mut completed = Vec::new();
                completed
                    .try_reserve_exact(next_len)
                    .map_err(|_| CoreError::Allocation)?;
                for layer in &self.completed {
                    completed.push(layer.try_clone()?);
                }
                completed.push(self.active.try_clone()?);
                Ok(Self {
                    completed,
                    active: AxisRelation::initial()?,
                })
            }
        }
    }

    fn validate(&self) -> Result<(), CoreError> {
        for layer in self.layers() {
            layer.validate()?;
        }
        Ok(())
    }
}

#[derive(Debug, Eq, PartialEq)]
pub struct PrimaryRelation {
    hierarchy: Hierarchy,
}

impl PrimaryRelation {
    #[must_use]
    pub const fn hierarchy(&self) -> &Hierarchy {
        &self.hierarchy
    }
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub enum ChartOrientation {
    Identity,
    Reversal,
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct ChartState {
    orientation: ChartOrientation,
}

impl ChartState {
    #[must_use]
    pub const fn orientation(self) -> ChartOrientation {
        self.orientation
    }
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub enum TransferDirection {
    PlusToMinus,
    MinusToPlus,
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct TransferState {
    direction: TransferDirection,
}

impl TransferState {
    #[must_use]
    pub const fn direction(self) -> TransferDirection {
        self.direction
    }
}

#[derive(Debug, Eq, PartialEq)]
pub struct LiftedState {
    xi: PrimitiveState,
    p: PrimaryRelation,
    omega_plus: ChartState,
    omega_minus: ChartState,
    transfer_plus_to_minus: TransferState,
    transfer_minus_to_plus: TransferState,
    version: BigNat,
    fingerprint: [u8; 32],
}

impl LiftedState {
    pub fn initial() -> Result<Self, CoreError> {
        let mut state = Self {
            xi: PrimitiveState::initial()?,
            p: PrimaryRelation {
                hierarchy: Hierarchy::initial()?,
            },
            omega_plus: ChartState {
                orientation: ChartOrientation::Identity,
            },
            omega_minus: ChartState {
                orientation: ChartOrientation::Reversal,
            },
            transfer_plus_to_minus: TransferState {
                direction: TransferDirection::PlusToMinus,
            },
            transfer_minus_to_plus: TransferState {
                direction: TransferDirection::MinusToPlus,
            },
            version: BigNat::zero(),
            fingerprint: [0; 32],
        };
        state.validate_structure()?;
        state.fingerprint = canonical_fingerprint(&state)?;
        Ok(state)
    }

    pub(crate) fn from_snapshot(
        xi: PrimitiveState,
        hierarchy: Hierarchy,
        version: BigNat,
        fingerprint: [u8; 32],
    ) -> Result<Self, CoreError> {
        let state = Self {
            xi,
            p: PrimaryRelation { hierarchy },
            omega_plus: ChartState {
                orientation: ChartOrientation::Identity,
            },
            omega_minus: ChartState {
                orientation: ChartOrientation::Reversal,
            },
            transfer_plus_to_minus: TransferState {
                direction: TransferDirection::PlusToMinus,
            },
            transfer_minus_to_plus: TransferState {
                direction: TransferDirection::MinusToPlus,
            },
            version,
            fingerprint,
        };
        state.validate()?;
        Ok(state)
    }

    #[must_use]
    pub const fn xi(&self) -> &PrimitiveState {
        &self.xi
    }

    #[must_use]
    pub const fn primary_relation(&self) -> &PrimaryRelation {
        &self.p
    }

    #[must_use]
    pub const fn omega_plus(&self) -> ChartState {
        self.omega_plus
    }

    #[must_use]
    pub const fn omega_minus(&self) -> ChartState {
        self.omega_minus
    }

    #[must_use]
    pub const fn transfer_plus_to_minus(&self) -> TransferState {
        self.transfer_plus_to_minus
    }

    #[must_use]
    pub const fn transfer_minus_to_plus(&self) -> TransferState {
        self.transfer_minus_to_plus
    }

    #[must_use]
    pub const fn version(&self) -> &BigNat {
        &self.version
    }

    #[must_use]
    pub const fn fingerprint(&self) -> &[u8; 32] {
        &self.fingerprint
    }

    pub fn canonical_bytes(&self) -> Result<Vec<u8>, CoreError> {
        canonical_bytes(self)
    }

    pub fn validate(&self) -> Result<(), CoreError> {
        self.validate_structure()?;
        if canonical_fingerprint(self)? != self.fingerprint {
            return Err(CoreError::InvalidState("full-state fingerprint mismatch"));
        }
        Ok(())
    }

    pub(crate) fn validate_recurrence(&self) -> Result<(), CoreError> {
        let mut replay = Self::initial()?;
        let mut workspace = TickWorkspace::unbounded();
        for index in 0..self.xi.word.len() {
            let retained = self.xi.word.primitive(index)?;
            let outcome = replay.tick(&mut workspace)?;
            if outcome.receipt().primitive() != retained {
                return Err(CoreError::InvalidState(
                    "retained word disagrees with self-emitted recurrence",
                ));
            }
            replay = outcome.into_parts().0;
        }
        if replay != *self {
            return Err(CoreError::InvalidState(
                "restored state disagrees with recurrence replay",
            ));
        }
        Ok(())
    }

    #[cfg(test)]
    pub(crate) fn replace_active_point_for_test(
        &mut self,
        index: usize,
        value: GaussianRational,
    ) {
        self.p.hierarchy.active.points[index] = value;
    }

    pub fn tick(&self, workspace: &mut TickWorkspace) -> Result<TickOutcome, CoreError> {
        self.validate_structure()?;
        if canonical_fingerprint_in(self, workspace.canonical_scratch())? != self.fingerprint {
            return Err(CoreError::InvalidState("full-state fingerprint mismatch"));
        }
        let emission = self.xi.self_emit()?;
        self.check_provisioning(workspace, &emission)?;

        let candidate_xi = self.xi.candidate(&emission)?;
        #[cfg(test)]
        workspace.inject(CandidateStage::Xi)?;
        let candidate_p = PrimaryRelation {
            hierarchy: self.p.hierarchy.candidate(&self.xi, emission.primitive)?,
        };
        #[cfg(test)]
        workspace.inject(CandidateStage::PrimaryRelation)?;
        let candidate_omega_plus = ChartState {
            orientation: self.omega_plus.orientation,
        };
        #[cfg(test)]
        workspace.inject(CandidateStage::OmegaPlus)?;
        let candidate_omega_minus = ChartState {
            orientation: self.omega_minus.orientation,
        };
        #[cfg(test)]
        workspace.inject(CandidateStage::OmegaMinus)?;
        let candidate_plus_to_minus = TransferState {
            direction: self.transfer_plus_to_minus.direction,
        };
        #[cfg(test)]
        workspace.inject(CandidateStage::PlusToMinus)?;
        let candidate_minus_to_plus = TransferState {
            direction: self.transfer_minus_to_plus.direction,
        };
        #[cfg(test)]
        workspace.inject(CandidateStage::MinusToPlus)?;

        let mut candidate = Self {
            xi: candidate_xi,
            p: candidate_p,
            omega_plus: candidate_omega_plus,
            omega_minus: candidate_omega_minus,
            transfer_plus_to_minus: candidate_plus_to_minus,
            transfer_minus_to_plus: candidate_minus_to_plus,
            version: self.version.try_add_u64(1)?,
            fingerprint: [0; 32],
        };
        candidate.validate_structure()?;
        #[cfg(test)]
        workspace.inject(CandidateStage::Validation)?;
        candidate.fingerprint =
            canonical_fingerprint_in(&candidate, workspace.canonical_scratch())?;
        #[cfg(test)]
        workspace.inject(CandidateStage::Fingerprint)?;

        let receipt = TickReceipt {
            primitive: emission.primitive,
            reason: emission.reason,
            before_version: self.version.try_clone()?,
            after_version: candidate.version.try_clone()?,
            before_fingerprint: self.fingerprint,
            after_fingerprint: candidate.fingerprint,
        };
        Ok(TickOutcome {
            next_state: candidate,
            receipt,
        })
    }

    fn check_provisioning(
        &self,
        workspace: &mut TickWorkspace,
        emission: &Emission,
    ) -> Result<(), CoreError> {
        let pair_limbs = emission
            .next_u
            .limb_len()
            .max(emission.next_v.limb_len())
            .max(self.xi.u.limb_len())
            .max(self.xi.v.limb_len());
        workspace.require(ProvisionedResource::PairLimbs, pair_limbs)?;
        workspace.stage_pair(emission.next_u.limbs(), emission.next_v.limbs())?;
        let word_bytes = self
            .xi
            .word
            .len()
            .checked_add(4)
            .ok_or(CoreError::SizeOverflow)?
            / 4;
        workspace.require(ProvisionedResource::WordBytes, word_bytes)?;
        let active_points = match emission.primitive {
            Primitive::B => self
                .p
                .hierarchy
                .active
                .point_count()
                .checked_add(1)
                .ok_or(CoreError::SizeOverflow)?,
            Primitive::Q => self.p.hierarchy.active.point_count(),
            Primitive::L => 2,
        };
        workspace.require(ProvisionedResource::ActivePoints, active_points)?;
        let completed_layers = self
            .p
            .hierarchy
            .completed
            .len()
            .checked_add(if emission.primitive == Primitive::L { 1 } else { 0 })
            .ok_or(CoreError::SizeOverflow)?;
        workspace.require(ProvisionedResource::CompletedLayers, completed_layers)?;
        Ok(())
    }

    fn validate_structure(&self) -> Result<(), CoreError> {
        self.xi.validate()?;
        self.p.hierarchy.validate()?;
        if self.xi.a.cmp_usize(self.p.hierarchy.completed.len()) != Ordering::Equal {
            return Err(CoreError::InvalidState("A does not match completed hierarchy"));
        }
        if self.version.cmp_usize(self.xi.word.len()) != Ordering::Equal {
            return Err(CoreError::InvalidState(
                "state version does not match retained word length",
            ));
        }
        if self.omega_plus.orientation != ChartOrientation::Identity
            || self.omega_minus.orientation != ChartOrientation::Reversal
            || self.transfer_plus_to_minus.direction != TransferDirection::PlusToMinus
            || self.transfer_minus_to_plus.direction != TransferDirection::MinusToPlus
        {
            return Err(CoreError::InvalidState("chart or transfer descriptor changed"));
        }
        Ok(())
    }
}

#[derive(Debug, Eq, PartialEq)]
pub struct TickReceipt {
    primitive: Primitive,
    reason: EmissionReason,
    before_version: BigNat,
    after_version: BigNat,
    before_fingerprint: [u8; 32],
    after_fingerprint: [u8; 32],
}

impl TickReceipt {
    #[must_use]
    pub const fn primitive(&self) -> Primitive {
        self.primitive
    }

    #[must_use]
    pub const fn reason(&self) -> EmissionReason {
        self.reason
    }

    #[must_use]
    pub const fn before_version(&self) -> &BigNat {
        &self.before_version
    }

    #[must_use]
    pub const fn after_version(&self) -> &BigNat {
        &self.after_version
    }

    #[must_use]
    pub const fn before_fingerprint(&self) -> &[u8; 32] {
        &self.before_fingerprint
    }

    #[must_use]
    pub const fn after_fingerprint(&self) -> &[u8; 32] {
        &self.after_fingerprint
    }
}

#[derive(Debug, Eq, PartialEq)]
pub struct TickOutcome {
    next_state: LiftedState,
    receipt: TickReceipt,
}

impl TickOutcome {
    #[must_use]
    pub const fn state(&self) -> &LiftedState {
        &self.next_state
    }

    #[must_use]
    pub const fn receipt(&self) -> &TickReceipt {
        &self.receipt
    }

    #[must_use]
    pub fn into_parts(self) -> (LiftedState, TickReceipt) {
        (self.next_state, self.receipt)
    }
}
