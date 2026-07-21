#![no_std]
#![doc = "Exact OI-1 through OI-4 engine for the accepted Orthad v1.3 recurrence."]
#![doc = ""]
#![doc = "The public transition accepts a state and workspace, never an operator."]
#![doc = ""]
#![doc = "```compile_fail"]
#![doc = "use orthad_core::{LiftedState, Primitive, TickWorkspace};"]
#![doc = "let state = LiftedState::initial().unwrap();"]
#![doc = "let mut workspace = TickWorkspace::unbounded();"]
#![doc = "let _ = state.tick(Primitive::B, &mut workspace);"]
#![doc = "```"]
#![doc = ""]
#![doc = "Transfer directions are type-distinct."]
#![doc = ""]
#![doc = "```compile_fail"]
#![doc = "use orthad_core::{LiftedState, MinusPointRef, PointRef};"]
#![doc = "let state = LiftedState::initial().unwrap();"]
#![doc = "let source = MinusPointRef::new(PointRef::new(0, 0));"]
#![doc = "let _ = state.plus_to_minus_image(source);"]
#![doc = "```"]

extern crate alloc;

mod canonical;
mod cortex_read;
mod persistence;
mod query;
mod runner;
mod sha256;
mod state;
mod word;

#[cfg(test)]
mod cortex_port_tests;

#[cfg(test)]
mod world_admission_tests;

pub use query::{
    ExactObservation, ExactPair, ExactQuery, LayerRef, LayerSummary,
    MinusPointImage, MinusPointRef, PlusPointImage, PlusPointRef, PointRef,
    QueryError,
};
pub use persistence::{
    decode_snapshot, encode_snapshot, extend_cp12_snapshot,
    split_cp12_snapshot, CellBinding, Cp12Snapshot, LiftedResidency,
    RestoredSnapshot, SnapshotError, SnapshotReceipt,
};
pub use runner::{run_ticks, RunFailure, RunOutcome};
pub use state::{
    AxisRelation, ChartOrientation, ChartState, Hierarchy, LiftedState,
    PrimaryRelation, PrimitiveState, TickOutcome, TickReceipt, TransferDirection,
    TransferState,
};
pub use word::PrimitiveWord;

use orthad_arithmetic::ArithmeticError;

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
#[repr(u8)]
pub enum Primitive {
    B = 1,
    Q = 2,
    L = 3,
}

impl Primitive {
    #[must_use]
    pub const fn ascii(self) -> u8 {
        match self {
            Self::B => b'B',
            Self::Q => b'Q',
            Self::L => b'L',
        }
    }

    pub(crate) const fn code(self) -> u8 {
        self as u8
    }

    pub(crate) const fn from_code(code: u8) -> Option<Self> {
        match code {
            1 => Some(Self::B),
            2 => Some(Self::Q),
            3 => Some(Self::L),
            _ => None,
        }
    }
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub enum EmissionReason {
    BNextWithinCapacity,
    BFinalCrossing,
    QBBlockedPositionAvailable,
    LDomainSaturated,
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub enum ProvisionedResource {
    PairLimbs,
    WordBytes,
    ActivePoints,
    CompletedLayers,
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct ProvisioningDemand {
    pub resource: ProvisionedResource,
    pub required: usize,
    pub provisioned: usize,
}

#[derive(Clone, Debug, Eq, PartialEq)]
pub enum CoreError {
    Allocation,
    Arithmetic(ArithmeticError),
    InvalidState(&'static str),
    InvalidWord,
    ProvisioningRequired(ProvisioningDemand),
    SizeOverflow,
}

impl From<ArithmeticError> for CoreError {
    fn from(error: ArithmeticError) -> Self {
        Self::Arithmetic(error)
    }
}

#[derive(Clone, Debug, Eq, PartialEq)]
pub struct TickWorkspace {
    pair_limbs: usize,
    word_bytes: usize,
    active_points: usize,
    completed_layers: usize,
    limb_scratch: alloc::vec::Vec<u64>,
    canonical_scratch: alloc::vec::Vec<u8>,
    #[cfg(test)]
    failure_stage: Option<CandidateStage>,
}

#[cfg(test)]
#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub(crate) enum CandidateStage {
    Xi,
    PrimaryRelation,
    OmegaPlus,
    OmegaMinus,
    PlusToMinus,
    MinusToPlus,
    Validation,
    Fingerprint,
}

impl TickWorkspace {
    #[must_use]
    pub const fn unbounded() -> Self {
        Self {
            pair_limbs: usize::MAX,
            word_bytes: usize::MAX,
            active_points: usize::MAX,
            completed_layers: usize::MAX,
            limb_scratch: alloc::vec::Vec::new(),
            canonical_scratch: alloc::vec::Vec::new(),
            #[cfg(test)]
            failure_stage: None,
        }
    }

    #[must_use]
    pub const fn provisioned(
        pair_limbs: usize,
        word_bytes: usize,
        active_points: usize,
        completed_layers: usize,
    ) -> Self {
        Self {
            pair_limbs,
            word_bytes,
            active_points,
            completed_layers,
            limb_scratch: alloc::vec::Vec::new(),
            canonical_scratch: alloc::vec::Vec::new(),
            #[cfg(test)]
            failure_stage: None,
        }
    }

    pub fn grow_pair_limbs(&mut self, value: usize) {
        self.pair_limbs = self.pair_limbs.max(value);
    }

    pub fn grow_word_bytes(&mut self, value: usize) {
        self.word_bytes = self.word_bytes.max(value);
    }

    pub fn grow_active_points(&mut self, value: usize) {
        self.active_points = self.active_points.max(value);
    }

    pub fn grow_completed_layers(&mut self, value: usize) {
        self.completed_layers = self.completed_layers.max(value);
    }

    pub(crate) fn require(
        &self,
        resource: ProvisionedResource,
        required: usize,
    ) -> Result<(), CoreError> {
        let provisioned = match resource {
            ProvisionedResource::PairLimbs => self.pair_limbs,
            ProvisionedResource::WordBytes => self.word_bytes,
            ProvisionedResource::ActivePoints => self.active_points,
            ProvisionedResource::CompletedLayers => self.completed_layers,
        };
        if required > provisioned {
            Err(CoreError::ProvisioningRequired(ProvisioningDemand {
                resource,
                required,
                provisioned,
            }))
        } else {
            Ok(())
        }
    }

    pub(crate) fn stage_pair(
        &mut self,
        left: &[u64],
        right: &[u64],
    ) -> Result<(), CoreError> {
        let required = left
            .len()
            .checked_add(right.len())
            .ok_or(CoreError::SizeOverflow)?;
        self.limb_scratch.clear();
        self.limb_scratch
            .try_reserve_exact(required)
            .map_err(|_| CoreError::Allocation)?;
        self.limb_scratch.extend_from_slice(left);
        self.limb_scratch.extend_from_slice(right);
        Ok(())
    }

    pub(crate) fn canonical_scratch(&mut self) -> &mut alloc::vec::Vec<u8> {
        &mut self.canonical_scratch
    }

    #[cfg(test)]
    pub(crate) fn fail_after(stage: CandidateStage) -> Self {
        let mut workspace = Self::unbounded();
        workspace.failure_stage = Some(stage);
        workspace
    }

    #[cfg(test)]
    pub(crate) fn inject(&self, stage: CandidateStage) -> Result<(), CoreError> {
        if self.failure_stage == Some(stage) {
            Err(CoreError::Allocation)
        } else {
            Ok(())
        }
    }
}

impl Default for TickWorkspace {
    fn default() -> Self {
        Self::unbounded()
    }
}

#[cfg(test)]
mod tests;
