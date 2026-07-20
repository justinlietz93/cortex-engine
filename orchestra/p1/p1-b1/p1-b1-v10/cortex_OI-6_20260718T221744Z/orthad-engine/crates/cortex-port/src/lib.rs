#![no_std]
#![doc = "Read-only OI-4 Cortex port over an exact Orthad observation source."]
#![doc = ""]
#![doc = "The port has no advancement method."]
#![doc = ""]
#![doc = "```compile_fail"]
#![doc = "use cortex_port::CortexReadPort;"]
#![doc = "fn illegal(port: &CortexReadPort<'_>) { port.tick(); }"]
#![doc = "```"]
#![doc = ""]
#![doc = "A query accepts one declared exact read, with no extra host input."]
#![doc = ""]
#![doc = "```compile_fail"]
#![doc = "use cortex_port::{CortexReadPort, ReadQuery};"]
#![doc = "fn illegal(port: &CortexReadPort<'_>) {"]
#![doc = "    let _ = port.observe(ReadQuery::LayerSummary, 60_u64);"]
#![doc = "}"]
#![doc = "```"]
#![doc = ""]
#![doc = "The underlying source is not exposed through the gameplay surface."]
#![doc = ""]
#![doc = "```compile_fail"]
#![doc = "use cortex_port::CortexReadPort;"]
#![doc = "fn illegal(port: &CortexReadPort<'_>) { let _ = port.source(); }"]
#![doc = "```"]

use orthad_read_contract::ExactReadSource;
pub use orthad_read_contract::{
    ExactPair, LayerRef, LayerSummary, MinusPointImage, MinusPointRef, PlusPointImage,
    PlusPointRef, PointRef, ReadBinding, ReadError, ReadObservation, ReadQuery, ReadValue,
    READ_CONTRACT_VERSION,
};

#[derive(Clone, Debug, Eq, PartialEq)]
pub enum PortError {
    Read(ReadError),
    StaleVersion,
    StaleFingerprint,
    SourceBindingMismatch,
    SourceQueryMismatch,
    SourceValueMismatch,
}

impl From<ReadError> for PortError {
    fn from(error: ReadError) -> Self {
        Self::Read(error)
    }
}

pub struct CortexReadPort<'a> {
    source: &'a dyn ExactReadSource,
    binding: ReadBinding,
}

impl<'a> CortexReadPort<'a> {
    pub fn bind(source: &'a dyn ExactReadSource) -> Result<Self, PortError> {
        let binding = source.current_binding()?;
        Ok(Self { source, binding })
    }

    pub fn bind_at(
        source: &'a dyn ExactReadSource,
        expected: &ReadBinding,
    ) -> Result<Self, PortError> {
        let binding = source.current_binding()?;
        if binding.state_version() != expected.state_version() {
            return Err(PortError::StaleVersion);
        }
        if binding.state_fingerprint() != expected.state_fingerprint() {
            return Err(PortError::StaleFingerprint);
        }
        Ok(Self { source, binding })
    }

    #[must_use]
    pub const fn binding(&self) -> &ReadBinding {
        &self.binding
    }

    pub fn observe(&self, query: ReadQuery) -> Result<ReadObservation, PortError> {
        let observation = self.source.observe_exact(&self.binding, query)?;
        if observation.binding() != &self.binding {
            return Err(PortError::SourceBindingMismatch);
        }
        if observation.query() != query {
            return Err(PortError::SourceQueryMismatch);
        }
        if !observation.is_well_typed() {
            return Err(PortError::SourceValueMismatch);
        }
        Ok(observation)
    }
}

#[cfg(test)]
mod tests {
    use orthad_read_contract::{
        BigNat, ExactReadSource, LayerRef, LayerSummary, ReadBinding, ReadError, ReadObservation,
        ReadQuery, ReadValue,
    };

    use super::{CortexReadPort, PortError};

    struct FixtureSource {
        fingerprint: [u8; 32],
        wrong_binding: bool,
        wrong_query: bool,
    }

    impl FixtureSource {
        fn binding(&self) -> ReadBinding {
            ReadBinding::new(BigNat::try_from_u64(9).unwrap(), self.fingerprint)
        }
    }

    impl ExactReadSource for FixtureSource {
        fn current_binding(&self) -> Result<ReadBinding, ReadError> {
            Ok(self.binding())
        }

        fn observe_exact(
            &self,
            expected: &ReadBinding,
            query: ReadQuery,
        ) -> Result<ReadObservation, ReadError> {
            if expected != &self.binding() {
                return Err(ReadError::StaleFingerprint);
            }
            let binding = if self.wrong_binding {
                ReadBinding::new(BigNat::try_from_u64(10).unwrap(), self.fingerprint)
            } else {
                self.binding()
            };
            let returned_query = if self.wrong_query {
                ReadQuery::PointCount {
                    layer: LayerRef::new(0),
                }
            } else {
                query
            };
            let value = if self.wrong_query {
                ReadValue::PointCount(2)
            } else {
                ReadValue::LayerSummary(LayerSummary::new(0, LayerRef::new(0)))
            };
            ReadObservation::new(binding, returned_query, value)
        }
    }

    #[test]
    fn bind_and_observe_preserve_the_exact_binding() {
        let source = FixtureSource {
            fingerprint: [0x31; 32],
            wrong_binding: false,
            wrong_query: false,
        };
        let port = CortexReadPort::bind(&source).unwrap();
        let observation = port.observe(ReadQuery::LayerSummary).unwrap();
        assert_eq!(observation.binding(), port.binding());
        assert_eq!(observation.query(), ReadQuery::LayerSummary);
    }

    #[test]
    fn bind_at_rejects_stale_version_and_fingerprint() {
        let source = FixtureSource {
            fingerprint: [0x41; 32],
            wrong_binding: false,
            wrong_query: false,
        };
        let stale_version = ReadBinding::new(BigNat::try_from_u64(8).unwrap(), [0x41; 32]);
        assert!(matches!(
            CortexReadPort::bind_at(&source, &stale_version),
            Err(PortError::StaleVersion)
        ));
        let stale_fingerprint = ReadBinding::new(BigNat::try_from_u64(9).unwrap(), [0x42; 32]);
        assert!(matches!(
            CortexReadPort::bind_at(&source, &stale_fingerprint),
            Err(PortError::StaleFingerprint)
        ));
    }

    #[test]
    fn source_substitution_fails_closed() {
        let wrong_binding = FixtureSource {
            fingerprint: [0x51; 32],
            wrong_binding: true,
            wrong_query: false,
        };
        let port = CortexReadPort::bind(&wrong_binding).unwrap();
        assert_eq!(
            port.observe(ReadQuery::LayerSummary),
            Err(PortError::SourceBindingMismatch)
        );

        let wrong_query = FixtureSource {
            fingerprint: [0x61; 32],
            wrong_binding: false,
            wrong_query: true,
        };
        let port = CortexReadPort::bind(&wrong_query).unwrap();
        assert_eq!(
            port.observe(ReadQuery::LayerSummary),
            Err(PortError::SourceQueryMismatch)
        );
    }
}
