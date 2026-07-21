use core::convert::TryFrom;

use orthad_arithmetic::ArithmeticError;
use orthad_read_contract::{
    ExactPair as ReadPair, ExactReadSource, LayerRef as ReadLayerRef,
    LayerSummary as ReadLayerSummary, MinusPointImage as ReadMinusPointImage,
    PlusPointImage as ReadPlusPointImage, PointRef as ReadPointRef, ReadBinding, ReadError,
    ReadObservation, ReadQuery, ReadValue,
};

use crate::{
    CoreError, LayerRef, LiftedState, MinusPointImage, MinusPointRef, PlusPointImage, PlusPointRef,
    PointRef, QueryError,
};

fn usize_to_u64(value: usize) -> Result<u64, ReadError> {
    u64::try_from(value).map_err(|_| ReadError::IndexTooWide)
}

fn read_layer(reference: ReadLayerRef) -> Result<LayerRef, ReadError> {
    let ordinal = usize::try_from(reference.ordinal()).map_err(|_| ReadError::IndexTooWide)?;
    Ok(LayerRef::new(ordinal))
}

fn read_point(reference: ReadPointRef) -> Result<PointRef, ReadError> {
    let layer =
        usize::try_from(reference.layer().ordinal()).map_err(|_| ReadError::IndexTooWide)?;
    let point = usize::try_from(reference.point_ordinal()).map_err(|_| ReadError::IndexTooWide)?;
    Ok(PointRef::new(layer, point))
}

fn core_layer(reference: LayerRef) -> Result<ReadLayerRef, ReadError> {
    Ok(ReadLayerRef::new(usize_to_u64(reference.ordinal())?))
}

fn core_point(reference: PointRef) -> Result<ReadPointRef, ReadError> {
    Ok(ReadPointRef::new(
        usize_to_u64(reference.layer().ordinal())?,
        usize_to_u64(reference.point_ordinal())?,
    ))
}

fn map_core_error(error: CoreError) -> ReadError {
    match error {
        CoreError::Allocation => ReadError::Arithmetic(ArithmeticError::Allocation),
        CoreError::Arithmetic(error) => ReadError::Arithmetic(error),
        CoreError::SizeOverflow => ReadError::IndexTooWide,
        CoreError::InvalidState(_)
        | CoreError::InvalidWord
        | CoreError::ProvisioningRequired(_) => ReadError::SourceInvalid,
    }
}

fn map_query_error(error: QueryError) -> ReadError {
    match error {
        QueryError::Core(error) => map_core_error(error),
        QueryError::LayerOutOfRange {
            requested,
            layer_count,
        } => match (core_layer(requested), usize_to_u64(layer_count)) {
            (Ok(requested), Ok(layer_count)) => ReadError::LayerOutOfRange {
                requested,
                layer_count,
            },
            _ => ReadError::IndexTooWide,
        },
        QueryError::PointOutOfRange {
            requested,
            point_count,
        } => match (core_point(requested), usize_to_u64(point_count)) {
            (Ok(requested), Ok(point_count)) => ReadError::PointOutOfRange {
                requested,
                point_count,
            },
            _ => ReadError::IndexTooWide,
        },
        QueryError::ExpectedSameLayer { left, right } => {
            match (core_point(left), core_point(right)) {
                (Ok(left), Ok(right)) => ReadError::ExpectedSameLayer { left, right },
                _ => ReadError::IndexTooWide,
            }
        }
        QueryError::ExpectedDistinctLayers { left, right } => {
            match (core_point(left), core_point(right)) {
                (Ok(left), Ok(right)) => ReadError::ExpectedDistinctLayers { left, right },
                _ => ReadError::IndexTooWide,
            }
        }
        QueryError::PairNotInPrimaryRelation { left, right } => {
            match (core_point(left), core_point(right)) {
                (Ok(left), Ok(right)) => ReadError::PairNotInPrimaryRelation { left, right },
                _ => ReadError::IndexTooWide,
            }
        }
        QueryError::ObservationVersionMismatch => ReadError::StaleVersion,
        QueryError::ObservationFingerprintMismatch => ReadError::StaleFingerprint,
    }
}

fn plus_image(
    expected: ReadPointRef,
    image: PlusPointImage,
) -> Result<ReadPlusPointImage, ReadError> {
    let (base, value) = image.into_parts();
    if core_point(base)? != expected {
        return Err(ReadError::SourceInvalid);
    }
    Ok(ReadPlusPointImage::new(expected, value))
}

fn minus_image(
    expected: ReadPointRef,
    image: MinusPointImage,
) -> Result<ReadMinusPointImage, ReadError> {
    let (base, value) = image.into_parts();
    if core_point(base)? != expected {
        return Err(ReadError::SourceInvalid);
    }
    Ok(ReadMinusPointImage::new(expected, value))
}

impl ExactReadSource for LiftedState {
    fn current_binding(&self) -> Result<ReadBinding, ReadError> {
        self.validate().map_err(map_core_error)?;
        Ok(ReadBinding::new(
            self.version().try_clone()?,
            *self.fingerprint(),
        ))
    }

    fn observe_exact(
        &self,
        expected: &ReadBinding,
        query: ReadQuery,
    ) -> Result<ReadObservation, ReadError> {
        let binding = self.current_binding()?;
        if binding.state_version() != expected.state_version() {
            return Err(ReadError::StaleVersion);
        }
        if binding.state_fingerprint() != expected.state_fingerprint() {
            return Err(ReadError::StaleFingerprint);
        }

        let value = match query {
            ReadQuery::LayerSummary => {
                let summary = self.layer_summary().map_err(map_query_error)?.into_value();
                ReadValue::LayerSummary(ReadLayerSummary::new(
                    usize_to_u64(summary.completed_count())?,
                    core_layer(summary.active_layer())?,
                ))
            }
            ReadQuery::PointCount { layer } => {
                let count = self
                    .point_count(read_layer(layer)?)
                    .map_err(map_query_error)?
                    .into_value();
                ReadValue::PointCount(usize_to_u64(count)?)
            }
            ReadQuery::PrimaryPoint { point } => {
                let value = self
                    .primary_point(read_point(point)?)
                    .map_err(map_query_error)?
                    .into_value();
                ReadValue::PrimaryPoint(value)
            }
            ReadQuery::SameLayerMembership { left, right } => {
                let value = self
                    .same_layer_membership(read_point(left)?, read_point(right)?)
                    .map_err(map_query_error)?
                    .into_value();
                ReadValue::SameLayerMembership(value)
            }
            ReadQuery::CrossLayerMembership { left, right } => {
                let value = self
                    .cross_layer_membership(read_point(left)?, read_point(right)?)
                    .map_err(map_query_error)?
                    .into_value();
                ReadValue::CrossLayerMembership(value)
            }
            ReadQuery::PlusChartImage { base } => {
                let image = self
                    .plus_chart_image(read_point(base)?)
                    .map_err(map_query_error)?
                    .into_value();
                ReadValue::PlusChartImage(plus_image(base, image)?)
            }
            ReadQuery::MinusChartImage { base } => {
                let image = self
                    .minus_chart_image(read_point(base)?)
                    .map_err(map_query_error)?
                    .into_value();
                ReadValue::MinusChartImage(minus_image(base, image)?)
            }
            ReadQuery::PlusToMinusImage { source } => {
                let image = self
                    .plus_to_minus_image(PlusPointRef::new(read_point(source.base())?))
                    .map_err(map_query_error)?
                    .into_value();
                ReadValue::PlusToMinusImage(minus_image(source.base(), image)?)
            }
            ReadQuery::MinusToPlusImage { source } => {
                let image = self
                    .minus_to_plus_image(MinusPointRef::new(read_point(source.base())?))
                    .map_err(map_query_error)?
                    .into_value();
                ReadValue::MinusToPlusImage(plus_image(source.base(), image)?)
            }
            ReadQuery::PlusChartRelationImage { left, right } => {
                let pair = self
                    .plus_chart_relation_image(read_point(left)?, read_point(right)?)
                    .map_err(map_query_error)?
                    .into_value();
                let (left_image, right_image) = pair.into_parts();
                ReadValue::PlusChartRelationImage(ReadPair::new(
                    plus_image(left, left_image)?,
                    plus_image(right, right_image)?,
                ))
            }
            ReadQuery::MinusChartRelationImage { left, right } => {
                let pair = self
                    .minus_chart_relation_image(read_point(left)?, read_point(right)?)
                    .map_err(map_query_error)?
                    .into_value();
                let (left_image, right_image) = pair.into_parts();
                ReadValue::MinusChartRelationImage(ReadPair::new(
                    minus_image(left, left_image)?,
                    minus_image(right, right_image)?,
                ))
            }
            ReadQuery::PlusToMinusRelationImage { left, right } => {
                let pair = self
                    .plus_to_minus_relation_image(
                        PlusPointRef::new(read_point(left.base())?),
                        PlusPointRef::new(read_point(right.base())?),
                    )
                    .map_err(map_query_error)?
                    .into_value();
                let (left_image, right_image) = pair.into_parts();
                ReadValue::PlusToMinusRelationImage(ReadPair::new(
                    minus_image(left.base(), left_image)?,
                    minus_image(right.base(), right_image)?,
                ))
            }
            ReadQuery::MinusToPlusRelationImage { left, right } => {
                let pair = self
                    .minus_to_plus_relation_image(
                        MinusPointRef::new(read_point(left.base())?),
                        MinusPointRef::new(read_point(right.base())?),
                    )
                    .map_err(map_query_error)?
                    .into_value();
                let (left_image, right_image) = pair.into_parts();
                ReadValue::MinusToPlusRelationImage(ReadPair::new(
                    plus_image(left.base(), left_image)?,
                    plus_image(right.base(), right_image)?,
                ))
            }
        };

        ReadObservation::new(binding, query, value)
    }
}
