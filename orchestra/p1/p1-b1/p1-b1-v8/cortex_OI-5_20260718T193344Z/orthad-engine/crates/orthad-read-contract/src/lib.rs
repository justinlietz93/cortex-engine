#![no_std]
#![doc = "Typed, immutable OI-4 read capability shared by Orthad and Cortex."]

use orthad_arithmetic::ArithmeticError;
pub use orthad_arithmetic::{BigNat, GaussianRational};

pub const READ_CONTRACT_VERSION: u16 = 1;

#[derive(Clone, Copy, Debug, Eq, Hash, PartialEq)]
pub struct LayerRef {
    ordinal: u64,
}

impl LayerRef {
    #[must_use]
    pub const fn new(ordinal: u64) -> Self {
        Self { ordinal }
    }

    #[must_use]
    pub const fn ordinal(self) -> u64 {
        self.ordinal
    }
}

#[derive(Clone, Copy, Debug, Eq, Hash, PartialEq)]
pub struct PointRef {
    layer: LayerRef,
    point_ordinal: u64,
}

impl PointRef {
    #[must_use]
    pub const fn new(layer_ordinal: u64, point_ordinal: u64) -> Self {
        Self {
            layer: LayerRef::new(layer_ordinal),
            point_ordinal,
        }
    }

    #[must_use]
    pub const fn layer(self) -> LayerRef {
        self.layer
    }

    #[must_use]
    pub const fn point_ordinal(self) -> u64 {
        self.point_ordinal
    }
}

#[derive(Clone, Copy, Debug, Eq, Hash, PartialEq)]
pub struct PlusPointRef {
    base: PointRef,
}

impl PlusPointRef {
    #[must_use]
    pub const fn new(base: PointRef) -> Self {
        Self { base }
    }

    #[must_use]
    pub const fn base(self) -> PointRef {
        self.base
    }
}

#[derive(Clone, Copy, Debug, Eq, Hash, PartialEq)]
pub struct MinusPointRef {
    base: PointRef,
}

impl MinusPointRef {
    #[must_use]
    pub const fn new(base: PointRef) -> Self {
        Self { base }
    }

    #[must_use]
    pub const fn base(self) -> PointRef {
        self.base
    }
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct LayerSummary {
    completed_count: u64,
    active_layer: LayerRef,
}

impl LayerSummary {
    #[must_use]
    pub const fn new(completed_count: u64, active_layer: LayerRef) -> Self {
        Self {
            completed_count,
            active_layer,
        }
    }

    #[must_use]
    pub const fn completed_count(self) -> u64 {
        self.completed_count
    }

    #[must_use]
    pub const fn active_layer(self) -> LayerRef {
        self.active_layer
    }
}

#[derive(Debug, Eq, PartialEq)]
pub struct PlusPointImage {
    base: PointRef,
    value: GaussianRational,
}

impl PlusPointImage {
    #[must_use]
    pub const fn new(base: PointRef, value: GaussianRational) -> Self {
        Self { base, value }
    }

    #[must_use]
    pub const fn base(&self) -> PointRef {
        self.base
    }

    #[must_use]
    pub const fn value(&self) -> &GaussianRational {
        &self.value
    }

    #[must_use]
    pub fn into_parts(self) -> (PointRef, GaussianRational) {
        (self.base, self.value)
    }
}

#[derive(Debug, Eq, PartialEq)]
pub struct MinusPointImage {
    base: PointRef,
    value: GaussianRational,
}

impl MinusPointImage {
    #[must_use]
    pub const fn new(base: PointRef, value: GaussianRational) -> Self {
        Self { base, value }
    }

    #[must_use]
    pub const fn base(&self) -> PointRef {
        self.base
    }

    #[must_use]
    pub const fn value(&self) -> &GaussianRational {
        &self.value
    }

    #[must_use]
    pub fn into_parts(self) -> (PointRef, GaussianRational) {
        (self.base, self.value)
    }
}

#[derive(Debug, Eq, PartialEq)]
pub struct ExactPair<T> {
    left: T,
    right: T,
}

impl<T> ExactPair<T> {
    #[must_use]
    pub const fn new(left: T, right: T) -> Self {
        Self { left, right }
    }

    #[must_use]
    pub const fn left(&self) -> &T {
        &self.left
    }

    #[must_use]
    pub const fn right(&self) -> &T {
        &self.right
    }

    #[must_use]
    pub fn into_parts(self) -> (T, T) {
        (self.left, self.right)
    }
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub enum ReadQuery {
    LayerSummary,
    PointCount {
        layer: LayerRef,
    },
    PrimaryPoint {
        point: PointRef,
    },
    SameLayerMembership {
        left: PointRef,
        right: PointRef,
    },
    CrossLayerMembership {
        left: PointRef,
        right: PointRef,
    },
    PlusChartImage {
        base: PointRef,
    },
    MinusChartImage {
        base: PointRef,
    },
    PlusToMinusImage {
        source: PlusPointRef,
    },
    MinusToPlusImage {
        source: MinusPointRef,
    },
    PlusChartRelationImage {
        left: PointRef,
        right: PointRef,
    },
    MinusChartRelationImage {
        left: PointRef,
        right: PointRef,
    },
    PlusToMinusRelationImage {
        left: PlusPointRef,
        right: PlusPointRef,
    },
    MinusToPlusRelationImage {
        left: MinusPointRef,
        right: MinusPointRef,
    },
}

#[derive(Debug, Eq, PartialEq)]
pub enum ReadValue {
    LayerSummary(LayerSummary),
    PointCount(u64),
    PrimaryPoint(GaussianRational),
    SameLayerMembership(bool),
    CrossLayerMembership(bool),
    PlusChartImage(PlusPointImage),
    MinusChartImage(MinusPointImage),
    PlusToMinusImage(MinusPointImage),
    MinusToPlusImage(PlusPointImage),
    PlusChartRelationImage(ExactPair<PlusPointImage>),
    MinusChartRelationImage(ExactPair<MinusPointImage>),
    PlusToMinusRelationImage(ExactPair<MinusPointImage>),
    MinusToPlusRelationImage(ExactPair<PlusPointImage>),
}

impl ReadValue {
    #[must_use]
    pub const fn matches_query(&self, query: ReadQuery) -> bool {
        matches!(
            (query, self),
            (ReadQuery::LayerSummary, Self::LayerSummary(_))
                | (ReadQuery::PointCount { .. }, Self::PointCount(_))
                | (ReadQuery::PrimaryPoint { .. }, Self::PrimaryPoint(_))
                | (
                    ReadQuery::SameLayerMembership { .. },
                    Self::SameLayerMembership(_)
                )
                | (
                    ReadQuery::CrossLayerMembership { .. },
                    Self::CrossLayerMembership(_)
                )
                | (ReadQuery::PlusChartImage { .. }, Self::PlusChartImage(_))
                | (ReadQuery::MinusChartImage { .. }, Self::MinusChartImage(_))
                | (
                    ReadQuery::PlusToMinusImage { .. },
                    Self::PlusToMinusImage(_)
                )
                | (
                    ReadQuery::MinusToPlusImage { .. },
                    Self::MinusToPlusImage(_)
                )
                | (
                    ReadQuery::PlusChartRelationImage { .. },
                    Self::PlusChartRelationImage(_)
                )
                | (
                    ReadQuery::MinusChartRelationImage { .. },
                    Self::MinusChartRelationImage(_)
                )
                | (
                    ReadQuery::PlusToMinusRelationImage { .. },
                    Self::PlusToMinusRelationImage(_)
                )
                | (
                    ReadQuery::MinusToPlusRelationImage { .. },
                    Self::MinusToPlusRelationImage(_)
                )
        )
    }
}

#[derive(Debug, Eq, PartialEq)]
pub struct ReadBinding {
    state_version: BigNat,
    state_fingerprint: [u8; 32],
}

impl ReadBinding {
    #[must_use]
    pub const fn new(state_version: BigNat, state_fingerprint: [u8; 32]) -> Self {
        Self {
            state_version,
            state_fingerprint,
        }
    }

    #[must_use]
    pub const fn state_version(&self) -> &BigNat {
        &self.state_version
    }

    #[must_use]
    pub const fn state_fingerprint(&self) -> &[u8; 32] {
        &self.state_fingerprint
    }

    pub fn try_clone(&self) -> Result<Self, ReadError> {
        Ok(Self::new(
            self.state_version.try_clone()?,
            self.state_fingerprint,
        ))
    }
}

#[derive(Debug, Eq, PartialEq)]
pub struct ReadObservation {
    contract_version: u16,
    binding: ReadBinding,
    query: ReadQuery,
    value: ReadValue,
}

impl ReadObservation {
    pub fn new(
        binding: ReadBinding,
        query: ReadQuery,
        value: ReadValue,
    ) -> Result<Self, ReadError> {
        if !value.matches_query(query) {
            return Err(ReadError::ObservationValueMismatch);
        }
        Ok(Self {
            contract_version: READ_CONTRACT_VERSION,
            binding,
            query,
            value,
        })
    }

    #[must_use]
    pub const fn contract_version(&self) -> u16 {
        self.contract_version
    }

    #[must_use]
    pub const fn binding(&self) -> &ReadBinding {
        &self.binding
    }

    #[must_use]
    pub const fn query(&self) -> ReadQuery {
        self.query
    }

    #[must_use]
    pub const fn value(&self) -> &ReadValue {
        &self.value
    }

    #[must_use]
    pub const fn is_well_typed(&self) -> bool {
        self.contract_version == READ_CONTRACT_VERSION && self.value.matches_query(self.query)
    }

    #[must_use]
    pub fn into_parts(self) -> (ReadBinding, ReadQuery, ReadValue) {
        (self.binding, self.query, self.value)
    }
}

#[derive(Clone, Debug, Eq, PartialEq)]
pub enum ReadError {
    Arithmetic(ArithmeticError),
    SourceInvalid,
    IndexTooWide,
    LayerOutOfRange {
        requested: LayerRef,
        layer_count: u64,
    },
    PointOutOfRange {
        requested: PointRef,
        point_count: u64,
    },
    ExpectedSameLayer {
        left: PointRef,
        right: PointRef,
    },
    ExpectedDistinctLayers {
        left: PointRef,
        right: PointRef,
    },
    PairNotInPrimaryRelation {
        left: PointRef,
        right: PointRef,
    },
    StaleVersion,
    StaleFingerprint,
    ObservationValueMismatch,
}

impl From<ArithmeticError> for ReadError {
    fn from(error: ArithmeticError) -> Self {
        Self::Arithmetic(error)
    }
}

pub trait ExactReadSource {
    fn current_binding(&self) -> Result<ReadBinding, ReadError>;

    fn observe_exact(
        &self,
        expected: &ReadBinding,
        query: ReadQuery,
    ) -> Result<ReadObservation, ReadError>;
}

#[cfg(test)]
mod tests {
    use super::*;

    fn binding() -> ReadBinding {
        ReadBinding::new(BigNat::try_from_u64(7).unwrap(), [0x5a; 32])
    }

    #[test]
    fn binding_clone_retains_exact_identity() {
        assert_eq!(binding().try_clone().unwrap(), binding());
    }

    #[test]
    fn observation_rejects_query_value_substitution() {
        assert_eq!(
            ReadObservation::new(
                binding(),
                ReadQuery::PointCount {
                    layer: LayerRef::new(0),
                },
                ReadValue::SameLayerMembership(true),
            ),
            Err(ReadError::ObservationValueMismatch)
        );
    }

    #[test]
    fn plus_and_minus_sources_remain_type_distinct() {
        let base = PointRef::new(2, 3);
        assert_ne!(
            ReadQuery::PlusToMinusImage {
                source: PlusPointRef::new(base),
            },
            ReadQuery::MinusToPlusImage {
                source: MinusPointRef::new(base),
            }
        );
    }
}
