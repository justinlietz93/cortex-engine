use orthad_arithmetic::{BigNat, GaussianRational};

use crate::{CoreError, LiftedState};

#[derive(Clone, Copy, Debug, Eq, Hash, PartialEq)]
pub struct LayerRef {
    ordinal: usize,
}

impl LayerRef {
    #[must_use]
    pub const fn new(ordinal: usize) -> Self {
        Self { ordinal }
    }

    #[must_use]
    pub const fn ordinal(self) -> usize {
        self.ordinal
    }
}

#[derive(Clone, Copy, Debug, Eq, Hash, PartialEq)]
pub struct PointRef {
    layer: LayerRef,
    point_ordinal: usize,
}

impl PointRef {
    #[must_use]
    pub const fn new(layer_ordinal: usize, point_ordinal: usize) -> Self {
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
    pub const fn point_ordinal(self) -> usize {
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
    completed_count: usize,
    active_layer: LayerRef,
}

impl LayerSummary {
    #[must_use]
    pub const fn completed_count(self) -> usize {
        self.completed_count
    }

    #[must_use]
    pub const fn active_layer(self) -> LayerRef {
        self.active_layer
    }
}

#[derive(Clone, Debug, Eq, PartialEq)]
pub struct PlusPointImage {
    base: PointRef,
    value: GaussianRational,
}

impl PlusPointImage {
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

#[derive(Clone, Debug, Eq, PartialEq)]
pub struct MinusPointImage {
    base: PointRef,
    value: GaussianRational,
}

impl MinusPointImage {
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

#[derive(Clone, Debug, Eq, PartialEq)]
pub struct ExactPair<T> {
    left: T,
    right: T,
}

impl<T> ExactPair<T> {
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
pub enum ExactQuery {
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

#[derive(Clone, Debug, Eq, PartialEq)]
pub struct ExactObservation<T> {
    state_version: BigNat,
    state_fingerprint: [u8; 32],
    normalized_query: ExactQuery,
    value: T,
}

impl<T> ExactObservation<T> {
    #[must_use]
    pub const fn state_version(&self) -> &BigNat {
        &self.state_version
    }

    #[must_use]
    pub const fn state_fingerprint(&self) -> &[u8; 32] {
        &self.state_fingerprint
    }

    #[must_use]
    pub const fn normalized_query(&self) -> &ExactQuery {
        &self.normalized_query
    }

    #[must_use]
    pub const fn value(&self) -> &T {
        &self.value
    }

    #[must_use]
    pub fn into_value(self) -> T {
        self.value
    }

    pub fn validate_binding(&self, state: &LiftedState) -> Result<(), QueryError> {
        state.validate()?;
        if &self.state_version != state.version() {
            return Err(QueryError::ObservationVersionMismatch);
        }
        if &self.state_fingerprint != state.fingerprint() {
            return Err(QueryError::ObservationFingerprintMismatch);
        }
        Ok(())
    }
}

#[derive(Clone, Debug, Eq, PartialEq)]
pub enum QueryError {
    Core(CoreError),
    LayerOutOfRange {
        requested: LayerRef,
        layer_count: usize,
    },
    PointOutOfRange {
        requested: PointRef,
        point_count: usize,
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
    ObservationVersionMismatch,
    ObservationFingerprintMismatch,
}

impl From<CoreError> for QueryError {
    fn from(error: CoreError) -> Self {
        Self::Core(error)
    }
}

impl LiftedState {
    pub fn layer_summary(&self) -> Result<ExactObservation<LayerSummary>, QueryError> {
        self.validate()?;
        let completed_count = self.primary_relation().hierarchy().completed_count();
        self.observe(
            ExactQuery::LayerSummary,
            LayerSummary {
                completed_count,
                active_layer: LayerRef::new(completed_count),
            },
        )
    }

    pub fn point_count(
        &self,
        layer: LayerRef,
    ) -> Result<ExactObservation<usize>, QueryError> {
        self.validate()?;
        let count = self.checked_layer(layer)?.point_count();
        self.observe(ExactQuery::PointCount { layer }, count)
    }

    pub fn primary_point(
        &self,
        point: PointRef,
    ) -> Result<ExactObservation<GaussianRational>, QueryError> {
        self.validate()?;
        let value = self.checked_point(point)?.try_clone().map_err(CoreError::from)?;
        self.observe(ExactQuery::PrimaryPoint { point }, value)
    }

    pub fn same_layer_membership(
        &self,
        left: PointRef,
        right: PointRef,
    ) -> Result<ExactObservation<bool>, QueryError> {
        self.validate()?;
        self.checked_point(left)?;
        self.checked_point(right)?;
        if left.layer() != right.layer() {
            return Err(QueryError::ExpectedSameLayer { left, right });
        }
        self.observe(
            ExactQuery::SameLayerMembership { left, right },
            left.point_ordinal() < right.point_ordinal(),
        )
    }

    pub fn cross_layer_membership(
        &self,
        left: PointRef,
        right: PointRef,
    ) -> Result<ExactObservation<bool>, QueryError> {
        self.validate()?;
        self.checked_point(left)?;
        self.checked_point(right)?;
        if left.layer() == right.layer() {
            return Err(QueryError::ExpectedDistinctLayers { left, right });
        }
        self.observe(ExactQuery::CrossLayerMembership { left, right }, true)
    }

    pub fn plus_chart_image(
        &self,
        base: PointRef,
    ) -> Result<ExactObservation<PlusPointImage>, QueryError> {
        self.validate()?;
        let value = self.plus_image(base)?;
        self.observe(ExactQuery::PlusChartImage { base }, value)
    }

    pub fn minus_chart_image(
        &self,
        base: PointRef,
    ) -> Result<ExactObservation<MinusPointImage>, QueryError> {
        self.validate()?;
        let value = self.minus_image(base)?;
        self.observe(ExactQuery::MinusChartImage { base }, value)
    }

    pub fn plus_to_minus_image(
        &self,
        source: PlusPointRef,
    ) -> Result<ExactObservation<MinusPointImage>, QueryError> {
        self.validate()?;
        let value = self.minus_image(source.base())?;
        self.observe(ExactQuery::PlusToMinusImage { source }, value)
    }

    pub fn minus_to_plus_image(
        &self,
        source: MinusPointRef,
    ) -> Result<ExactObservation<PlusPointImage>, QueryError> {
        self.validate()?;
        let value = self.plus_image(source.base())?;
        self.observe(ExactQuery::MinusToPlusImage { source }, value)
    }

    pub fn plus_chart_relation_image(
        &self,
        left: PointRef,
        right: PointRef,
    ) -> Result<ExactObservation<ExactPair<PlusPointImage>>, QueryError> {
        self.validate()?;
        self.require_relation_pair(left, right)?;
        let value = ExactPair {
            left: self.plus_image(left)?,
            right: self.plus_image(right)?,
        };
        self.observe(ExactQuery::PlusChartRelationImage { left, right }, value)
    }

    pub fn minus_chart_relation_image(
        &self,
        left: PointRef,
        right: PointRef,
    ) -> Result<ExactObservation<ExactPair<MinusPointImage>>, QueryError> {
        self.validate()?;
        self.require_relation_pair(left, right)?;
        let value = ExactPair {
            left: self.minus_image(left)?,
            right: self.minus_image(right)?,
        };
        self.observe(ExactQuery::MinusChartRelationImage { left, right }, value)
    }

    pub fn plus_to_minus_relation_image(
        &self,
        left: PlusPointRef,
        right: PlusPointRef,
    ) -> Result<ExactObservation<ExactPair<MinusPointImage>>, QueryError> {
        self.validate()?;
        self.require_relation_pair(left.base(), right.base())?;
        let value = ExactPair {
            left: self.minus_image(left.base())?,
            right: self.minus_image(right.base())?,
        };
        self.observe(
            ExactQuery::PlusToMinusRelationImage { left, right },
            value,
        )
    }

    pub fn minus_to_plus_relation_image(
        &self,
        left: MinusPointRef,
        right: MinusPointRef,
    ) -> Result<ExactObservation<ExactPair<PlusPointImage>>, QueryError> {
        self.validate()?;
        self.require_relation_pair(left.base(), right.base())?;
        let value = ExactPair {
            left: self.plus_image(left.base())?,
            right: self.plus_image(right.base())?,
        };
        self.observe(
            ExactQuery::MinusToPlusRelationImage { left, right },
            value,
        )
    }

    fn checked_layer(&self, layer: LayerRef) -> Result<&crate::AxisRelation, QueryError> {
        let hierarchy = self.primary_relation().hierarchy();
        hierarchy.layer(layer.ordinal()).ok_or(QueryError::LayerOutOfRange {
            requested: layer,
            layer_count: hierarchy.completed_count() + 1,
        })
    }

    fn checked_point(&self, point: PointRef) -> Result<&GaussianRational, QueryError> {
        let layer = self.checked_layer(point.layer())?;
        layer.point(point.point_ordinal()).ok_or(QueryError::PointOutOfRange {
            requested: point,
            point_count: layer.point_count(),
        })
    }

    fn plus_image(&self, base: PointRef) -> Result<PlusPointImage, QueryError> {
        let value = self.checked_point(base)?.try_clone().map_err(CoreError::from)?;
        Ok(PlusPointImage { base, value })
    }

    fn minus_image(&self, base: PointRef) -> Result<MinusPointImage, QueryError> {
        let layer = self.checked_layer(base.layer())?;
        if base.point_ordinal() >= layer.point_count() {
            return Err(QueryError::PointOutOfRange {
                requested: base,
                point_count: layer.point_count(),
            });
        }
        let reversed = layer.point_count() - 1 - base.point_ordinal();
        let value = layer
            .point(reversed)
            .ok_or(CoreError::InvalidState("missing reversed chart point"))?
            .try_clone()
            .map_err(CoreError::from)?;
        Ok(MinusPointImage { base, value })
    }

    fn require_relation_pair(
        &self,
        left: PointRef,
        right: PointRef,
    ) -> Result<(), QueryError> {
        self.checked_point(left)?;
        self.checked_point(right)?;
        if left.layer() == right.layer() && left.point_ordinal() >= right.point_ordinal() {
            return Err(QueryError::PairNotInPrimaryRelation { left, right });
        }
        Ok(())
    }

    fn observe<T>(
        &self,
        normalized_query: ExactQuery,
        value: T,
    ) -> Result<ExactObservation<T>, QueryError> {
        Ok(ExactObservation {
            state_version: self.version().try_clone().map_err(CoreError::from)?,
            state_fingerprint: *self.fingerprint(),
            normalized_query,
            value,
        })
    }
}
