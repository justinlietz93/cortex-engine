#![no_std]
#![doc = "OI-5 world-admission mechanism with an empty production policy registry."]
#![doc = ""]
#![doc = "Admission requests do not own an Orthad advancement capability."]
#![doc = ""]
#![doc = "```compile_fail"]
#![doc = "use cortex_world_admission::AdmissionRequest;"]
#![doc = "fn illegal(request: &AdmissionRequest<'_>) { request.tick(); }"]
#![doc = "```"]
#![doc = ""]
#![doc = "Policies receive declared observations, not the Cortex port."]
#![doc = ""]
#![doc = "```compile_fail"]
#![doc = "use cortex_world_admission::PolicyInput;"]
#![doc = "use cortex_port::ReadQuery;"]
#![doc = "fn illegal(input: PolicyInput<'_>) {"]
#![doc = "    let _ = input.observe(ReadQuery::LayerSummary);"]
#![doc = "}"]
#![doc = "```"]

extern crate alloc;

use alloc::vec::Vec;
use core::marker::PhantomData;

use cortex_port::{CortexReadPort, PortError, ReadBinding, ReadError, ReadObservation, ReadQuery};

#[derive(Clone, Copy, Debug, Eq, Ord, PartialEq, PartialOrd)]
pub struct PolicyId(u128);

impl PolicyId {
    #[must_use]
    pub const fn new(value: u128) -> Self {
        Self(value)
    }

    #[must_use]
    pub const fn value(self) -> u128 {
        self.0
    }

    #[must_use]
    pub const fn is_valid(self) -> bool {
        self.0 != 0
    }
}

#[derive(Clone, Copy, Debug, Eq, Ord, PartialEq, PartialOrd)]
pub struct PolicyVersion(u32);

impl PolicyVersion {
    #[must_use]
    pub const fn new(value: u32) -> Self {
        Self(value)
    }

    #[must_use]
    pub const fn value(self) -> u32 {
        self.0
    }

    #[must_use]
    pub const fn is_valid(self) -> bool {
        self.0 != 0
    }
}

#[derive(Clone, Copy, Debug, Eq, Ord, PartialEq, PartialOrd)]
pub struct CauseId(u128);

impl CauseId {
    #[must_use]
    pub const fn new(value: u128) -> Self {
        Self(value)
    }

    #[must_use]
    pub const fn value(self) -> u128 {
        self.0
    }

    #[must_use]
    pub const fn is_valid(self) -> bool {
        self.0 != 0
    }
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub enum CauseKind {
    ExternalInput,
    DomainWork,
    BoundaryMessage,
    RetainedWork,
    SubsystemEvent,
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct ExternalCause {
    id: CauseId,
    kind: CauseKind,
    source_scope: u64,
    source_sequence: u64,
    payload_fingerprint: [u8; 32],
}

impl ExternalCause {
    #[must_use]
    pub const fn new(
        id: CauseId,
        kind: CauseKind,
        source_scope: u64,
        source_sequence: u64,
        payload_fingerprint: [u8; 32],
    ) -> Self {
        Self {
            id,
            kind,
            source_scope,
            source_sequence,
            payload_fingerprint,
        }
    }

    #[must_use]
    pub const fn id(&self) -> CauseId {
        self.id
    }

    #[must_use]
    pub const fn kind(&self) -> CauseKind {
        self.kind
    }

    #[must_use]
    pub const fn source_scope(&self) -> u64 {
        self.source_scope
    }

    #[must_use]
    pub const fn source_sequence(&self) -> u64 {
        self.source_sequence
    }

    #[must_use]
    pub const fn payload_fingerprint(&self) -> &[u8; 32] {
        &self.payload_fingerprint
    }
}

#[derive(Clone, Copy, Debug, Eq, Ord, PartialEq, PartialOrd)]
pub struct ParticipantId(u128);

impl ParticipantId {
    #[must_use]
    pub const fn new(value: u128) -> Self {
        Self(value)
    }

    #[must_use]
    pub const fn value(self) -> u128 {
        self.0
    }

    #[must_use]
    pub const fn is_valid(self) -> bool {
        self.0 != 0
    }
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct ParticipantVersion {
    participant: ParticipantId,
    version: u64,
}

impl ParticipantVersion {
    #[must_use]
    pub const fn new(participant: ParticipantId, version: u64) -> Self {
        Self {
            participant,
            version,
        }
    }

    #[must_use]
    pub const fn participant(self) -> ParticipantId {
        self.participant
    }

    #[must_use]
    pub const fn version(self) -> u64 {
        self.version
    }
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub enum DescriptorFault {
    InvalidPolicyId,
    InvalidPolicyVersion,
    MissingQueryDeclaration,
    DuplicateQueryDeclaration,
    InvalidIntentLimit,
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct PolicyDescriptor<'a> {
    id: PolicyId,
    version: PolicyVersion,
    queries: &'a [ReadQuery],
    max_intents: usize,
}

impl<'a> PolicyDescriptor<'a> {
    #[must_use]
    pub const fn new(
        id: PolicyId,
        version: PolicyVersion,
        queries: &'a [ReadQuery],
        max_intents: usize,
    ) -> Self {
        Self {
            id,
            version,
            queries,
            max_intents,
        }
    }

    #[must_use]
    pub const fn id(self) -> PolicyId {
        self.id
    }

    #[must_use]
    pub const fn version(self) -> PolicyVersion {
        self.version
    }

    #[must_use]
    pub const fn queries(self) -> &'a [ReadQuery] {
        self.queries
    }

    #[must_use]
    pub const fn max_intents(self) -> usize {
        self.max_intents
    }

    pub fn validate(self) -> Result<(), DescriptorFault> {
        if !self.id.is_valid() {
            return Err(DescriptorFault::InvalidPolicyId);
        }
        if !self.version.is_valid() {
            return Err(DescriptorFault::InvalidPolicyVersion);
        }
        if self.queries.is_empty() {
            return Err(DescriptorFault::MissingQueryDeclaration);
        }
        if self.max_intents == 0 {
            return Err(DescriptorFault::InvalidIntentLimit);
        }
        for (index, query) in self.queries.iter().enumerate() {
            if self.queries[..index].contains(query) {
                return Err(DescriptorFault::DuplicateQueryDeclaration);
            }
        }
        Ok(())
    }
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub enum PolicyFault {
    InvalidInput,
    IntentCapacity,
    InvariantViolation,
}

pub struct PolicyInput<'a> {
    cause: &'a ExternalCause,
    observations: &'a [ReadObservation],
}

impl<'a> PolicyInput<'a> {
    #[must_use]
    pub const fn cause(&self) -> &'a ExternalCause {
        self.cause
    }

    #[must_use]
    pub const fn observations(&self) -> &'a [ReadObservation] {
        self.observations
    }

    #[must_use]
    pub fn observation(&self, index: usize) -> Option<&'a ReadObservation> {
        self.observations.get(index)
    }
}

pub struct IntentSink<'a, I> {
    intents: &'a mut Vec<I>,
    limit: usize,
}

impl<'a, I> IntentSink<'a, I> {
    fn new(intents: &'a mut Vec<I>, limit: usize) -> Self {
        Self { intents, limit }
    }

    pub fn push(&mut self, intent: I) -> Result<(), PolicyFault> {
        if self.intents.len() >= self.limit {
            return Err(PolicyFault::IntentCapacity);
        }
        self.intents.push(intent);
        Ok(())
    }

    #[must_use]
    pub fn len(&self) -> usize {
        self.intents.len()
    }

    #[must_use]
    pub fn is_empty(&self) -> bool {
        self.intents.is_empty()
    }

    #[must_use]
    pub fn remaining(&self) -> usize {
        self.limit - self.intents.len()
    }
}

pub trait AdmissionPolicy<I> {
    fn descriptor(&self) -> PolicyDescriptor<'_>;

    fn map(
        &self,
        input: PolicyInput<'_>,
        output: &mut IntentSink<'_, I>,
    ) -> Result<(), PolicyFault>;
}

pub trait PolicyRegistry<I> {
    fn resolve(&self, id: PolicyId) -> Option<&dyn AdmissionPolicy<I>>;
}

pub struct EmptyPolicyRegistry<I> {
    marker: PhantomData<fn() -> I>,
}

impl<I> EmptyPolicyRegistry<I> {
    #[must_use]
    pub const fn new() -> Self {
        Self {
            marker: PhantomData,
        }
    }
}

impl<I> Default for EmptyPolicyRegistry<I> {
    fn default() -> Self {
        Self::new()
    }
}

impl<I> PolicyRegistry<I> for EmptyPolicyRegistry<I> {
    fn resolve(&self, _id: PolicyId) -> Option<&dyn AdmissionPolicy<I>> {
        None
    }
}

pub trait CauseAuthority {
    fn is_registered(&self, cause: &ExternalCause) -> bool;
}

pub trait WorldReducer<I> {
    type Candidate;
    type Receipt;
    type Error;

    fn stage(
        &self,
        cause: &ExternalCause,
        participants: &[ParticipantVersion],
        intents: &[I],
    ) -> Result<Self::Candidate, Self::Error>;

    fn publish(&mut self, candidate: Self::Candidate) -> Self::Receipt;
}

#[derive(Clone, Copy, Debug)]
pub struct AdmissionRequest<'a> {
    policy_id: PolicyId,
    policy_version: PolicyVersion,
    cause: &'a ExternalCause,
    expected_orthad: &'a ReadBinding,
    participants: &'a [ParticipantVersion],
}

impl<'a> AdmissionRequest<'a> {
    #[must_use]
    pub const fn new(
        policy_id: PolicyId,
        policy_version: PolicyVersion,
        cause: &'a ExternalCause,
        expected_orthad: &'a ReadBinding,
        participants: &'a [ParticipantVersion],
    ) -> Self {
        Self {
            policy_id,
            policy_version,
            cause,
            expected_orthad,
            participants,
        }
    }

    #[must_use]
    pub const fn policy_id(self) -> PolicyId {
        self.policy_id
    }

    #[must_use]
    pub const fn policy_version(self) -> PolicyVersion {
        self.policy_version
    }

    #[must_use]
    pub const fn cause(self) -> &'a ExternalCause {
        self.cause
    }

    #[must_use]
    pub const fn expected_orthad(self) -> &'a ReadBinding {
        self.expected_orthad
    }

    #[must_use]
    pub const fn participants(self) -> &'a [ParticipantVersion] {
        self.participants
    }
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub enum WorkspaceError {
    Allocation,
}

pub struct AdmissionWorkspace<I> {
    observations: Vec<ReadObservation>,
    intents: Vec<I>,
}

impl<I> AdmissionWorkspace<I> {
    pub fn try_with_capacities(
        observation_capacity: usize,
        intent_capacity: usize,
    ) -> Result<Self, WorkspaceError> {
        let mut observations = Vec::new();
        observations
            .try_reserve_exact(observation_capacity)
            .map_err(|_| WorkspaceError::Allocation)?;
        let mut intents = Vec::new();
        intents
            .try_reserve_exact(intent_capacity)
            .map_err(|_| WorkspaceError::Allocation)?;
        Ok(Self {
            observations,
            intents,
        })
    }

    #[must_use]
    pub fn observation_capacity(&self) -> usize {
        self.observations.capacity()
    }

    #[must_use]
    pub fn intent_capacity(&self) -> usize {
        self.intents.capacity()
    }

    #[must_use]
    pub fn is_clear(&self) -> bool {
        self.observations.is_empty() && self.intents.is_empty()
    }

    fn clear(&mut self) {
        self.observations.clear();
        self.intents.clear();
    }
}

#[derive(Debug, Eq, PartialEq)]
pub enum AdmissionError<E> {
    InvalidPolicyRequest,
    UnknownPolicy,
    InvalidPolicyDescriptor(DescriptorFault),
    PolicyIdentityMismatch,
    PolicyVersionMismatch,
    InvalidCause,
    UnregisteredCause,
    StaleOrthadVersion,
    StaleOrthadFingerprint,
    ParticipantsMissing,
    ParticipantsNotCanonical,
    ObservationCapacity { required: usize, provisioned: usize },
    IntentCapacity { required: usize, provisioned: usize },
    Read(ReadError),
    Port(PortError),
    Policy(PolicyFault),
    World(E),
}

#[derive(Debug, Eq, PartialEq)]
pub struct AdmissionReceipt<R> {
    policy_id: PolicyId,
    policy_version: PolicyVersion,
    cause_id: CauseId,
    orthad_binding: ReadBinding,
    participant_count: usize,
    intent_count: usize,
    world_receipt: R,
}

impl<R> AdmissionReceipt<R> {
    #[must_use]
    pub const fn policy_id(&self) -> PolicyId {
        self.policy_id
    }

    #[must_use]
    pub const fn policy_version(&self) -> PolicyVersion {
        self.policy_version
    }

    #[must_use]
    pub const fn cause_id(&self) -> CauseId {
        self.cause_id
    }

    #[must_use]
    pub const fn orthad_binding(&self) -> &ReadBinding {
        &self.orthad_binding
    }

    #[must_use]
    pub const fn participant_count(&self) -> usize {
        self.participant_count
    }

    #[must_use]
    pub const fn intent_count(&self) -> usize {
        self.intent_count
    }

    #[must_use]
    pub const fn world_receipt(&self) -> &R {
        &self.world_receipt
    }

    #[must_use]
    pub fn into_world_receipt(self) -> R {
        self.world_receipt
    }
}

pub fn admit<I, R, C, W>(
    port: &CortexReadPort<'_>,
    request: AdmissionRequest<'_>,
    registry: &R,
    cause_authority: &C,
    world: &mut W,
    workspace: &mut AdmissionWorkspace<I>,
) -> Result<AdmissionReceipt<W::Receipt>, AdmissionError<W::Error>>
where
    R: PolicyRegistry<I> + ?Sized,
    C: CauseAuthority + ?Sized,
    W: WorldReducer<I>,
{
    workspace.clear();
    let result = (|| {
        if !request.policy_id.is_valid() || !request.policy_version.is_valid() {
            return Err(AdmissionError::InvalidPolicyRequest);
        }
        let policy = registry
            .resolve(request.policy_id)
            .ok_or(AdmissionError::UnknownPolicy)?;
        let descriptor = policy.descriptor();
        descriptor
            .validate()
            .map_err(AdmissionError::InvalidPolicyDescriptor)?;
        if descriptor.id() != request.policy_id {
            return Err(AdmissionError::PolicyIdentityMismatch);
        }
        if descriptor.version() != request.policy_version {
            return Err(AdmissionError::PolicyVersionMismatch);
        }
        if !request.cause.id().is_valid() {
            return Err(AdmissionError::InvalidCause);
        }
        if !cause_authority.is_registered(request.cause) {
            return Err(AdmissionError::UnregisteredCause);
        }
        if port.binding().state_version() != request.expected_orthad.state_version() {
            return Err(AdmissionError::StaleOrthadVersion);
        }
        if port.binding().state_fingerprint() != request.expected_orthad.state_fingerprint() {
            return Err(AdmissionError::StaleOrthadFingerprint);
        }
        validate_participants(request.participants)?;

        let query_count = descriptor.queries().len();
        if workspace.observation_capacity() < query_count {
            return Err(AdmissionError::ObservationCapacity {
                required: query_count,
                provisioned: workspace.observation_capacity(),
            });
        }
        if workspace.intent_capacity() < descriptor.max_intents() {
            return Err(AdmissionError::IntentCapacity {
                required: descriptor.max_intents(),
                provisioned: workspace.intent_capacity(),
            });
        }

        for query in descriptor.queries() {
            workspace
                .observations
                .push(port.observe(*query).map_err(AdmissionError::Port)?);
        }

        let input = PolicyInput {
            cause: request.cause,
            observations: &workspace.observations,
        };
        let mut output = IntentSink::new(&mut workspace.intents, descriptor.max_intents());
        policy
            .map(input, &mut output)
            .map_err(AdmissionError::Policy)?;

        let intent_count = workspace.intents.len();
        let candidate = world
            .stage(request.cause, request.participants, &workspace.intents)
            .map_err(AdmissionError::World)?;
        let orthad_binding = request
            .expected_orthad
            .try_clone()
            .map_err(AdmissionError::Read)?;
        let world_receipt = world.publish(candidate);
        Ok(AdmissionReceipt {
            policy_id: request.policy_id,
            policy_version: request.policy_version,
            cause_id: request.cause.id(),
            orthad_binding,
            participant_count: request.participants.len(),
            intent_count,
            world_receipt,
        })
    })();
    workspace.clear();
    result
}

fn validate_participants<E>(participants: &[ParticipantVersion]) -> Result<(), AdmissionError<E>> {
    if participants.is_empty() {
        return Err(AdmissionError::ParticipantsMissing);
    }
    if participants
        .iter()
        .any(|participant| !participant.participant().is_valid())
    {
        return Err(AdmissionError::ParticipantsNotCanonical);
    }
    if participants
        .windows(2)
        .any(|pair| pair[0].participant() >= pair[1].participant())
    {
        return Err(AdmissionError::ParticipantsNotCanonical);
    }
    Ok(())
}

#[cfg(test)]
mod tests {
    use core::cell::Cell;

    use cortex_port::{LayerRef, LayerSummary, ReadValue};
    use orthad_read_contract::{BigNat, ExactReadSource};

    use super::*;

    const TEST_POLICY_ID: PolicyId = PolicyId::new(0x1001);
    const TEST_POLICY_VERSION: PolicyVersion = PolicyVersion::new(1);
    const TEST_CAUSE_ID: CauseId = CauseId::new(0x2001);
    const TEST_PARTICIPANT: ParticipantId = ParticipantId::new(0x3001);
    const LAYER_QUERY: [ReadQuery; 1] = [ReadQuery::LayerSummary];
    const DUPLICATE_QUERIES: [ReadQuery; 2] = [ReadQuery::LayerSummary, ReadQuery::LayerSummary];

    struct Source {
        binding: ReadBinding,
        observations: Cell<usize>,
    }

    impl Source {
        fn new() -> Self {
            Self {
                binding: ReadBinding::new(BigNat::try_from_u64(45).unwrap(), [0x45; 32]),
                observations: Cell::new(0),
            }
        }
    }

    impl ExactReadSource for Source {
        fn current_binding(&self) -> Result<ReadBinding, ReadError> {
            self.binding.try_clone()
        }

        fn observe_exact(
            &self,
            expected: &ReadBinding,
            query: ReadQuery,
        ) -> Result<ReadObservation, ReadError> {
            if expected != &self.binding {
                return Err(ReadError::StaleFingerprint);
            }
            if query != ReadQuery::LayerSummary {
                return Err(ReadError::SourceInvalid);
            }
            self.observations.set(self.observations.get() + 1);
            ReadObservation::new(
                self.binding.try_clone()?,
                query,
                ReadValue::LayerSummary(LayerSummary::new(2, LayerRef::new(2))),
            )
        }
    }

    #[derive(Clone, Copy, Debug, Eq, PartialEq)]
    struct Intent {
        participant: ParticipantId,
        delta: u64,
    }

    struct TestPolicy<'a> {
        id: PolicyId,
        version: PolicyVersion,
        queries: &'a [ReadQuery],
        max_intents: usize,
        fail: bool,
    }

    impl AdmissionPolicy<Intent> for TestPolicy<'_> {
        fn descriptor(&self) -> PolicyDescriptor<'_> {
            PolicyDescriptor::new(self.id, self.version, self.queries, self.max_intents)
        }

        fn map(
            &self,
            input: PolicyInput<'_>,
            output: &mut IntentSink<'_, Intent>,
        ) -> Result<(), PolicyFault> {
            if self.fail {
                return Err(PolicyFault::InvariantViolation);
            }
            if input.observations().len() != 1
                || input.observation(0).map(ReadObservation::query) != Some(ReadQuery::LayerSummary)
            {
                return Err(PolicyFault::InvalidInput);
            }
            let completed = match input.observation(0).map(ReadObservation::value) {
                Some(ReadValue::LayerSummary(summary)) => summary.completed_count(),
                _ => return Err(PolicyFault::InvalidInput),
            };
            output.push(Intent {
                participant: TEST_PARTICIPANT,
                delta: completed + input.cause().source_sequence(),
            })
        }
    }

    struct OneRegistry<'a> {
        policy: &'a dyn AdmissionPolicy<Intent>,
    }

    impl PolicyRegistry<Intent> for OneRegistry<'_> {
        fn resolve(&self, _id: PolicyId) -> Option<&dyn AdmissionPolicy<Intent>> {
            Some(self.policy)
        }
    }

    struct TestCauseAuthority {
        registered: bool,
    }

    impl CauseAuthority for TestCauseAuthority {
        fn is_registered(&self, cause: &ExternalCause) -> bool {
            self.registered && cause.id() == TEST_CAUSE_ID
        }
    }

    #[derive(Clone, Copy, Debug, Eq, PartialEq)]
    enum WorldError {
        StaleParticipant,
        IntentCapacity,
        Invariant,
        Overflow,
    }

    #[derive(Clone, Copy, Debug, Eq, PartialEq)]
    struct Candidate {
        version: u64,
        value: u64,
    }

    #[derive(Clone, Copy, Debug, Eq, PartialEq)]
    struct WorldReceipt {
        version: u64,
        value: u64,
    }

    #[derive(Clone, Copy, Debug, Eq, PartialEq)]
    struct TestWorld {
        version: u64,
        value: u64,
        reject: bool,
    }

    impl TestWorld {
        const fn initial() -> Self {
            Self {
                version: 0,
                value: 10,
                reject: false,
            }
        }
    }

    impl WorldReducer<Intent> for TestWorld {
        type Candidate = Candidate;
        type Receipt = WorldReceipt;
        type Error = WorldError;

        fn stage(
            &self,
            _cause: &ExternalCause,
            participants: &[ParticipantVersion],
            intents: &[Intent],
        ) -> Result<Self::Candidate, Self::Error> {
            if self.reject {
                return Err(WorldError::Invariant);
            }
            if participants != [ParticipantVersion::new(TEST_PARTICIPANT, self.version)] {
                return Err(WorldError::StaleParticipant);
            }
            if intents.len() > 1 {
                return Err(WorldError::IntentCapacity);
            }
            let mut value = self.value;
            for intent in intents {
                if intent.participant != TEST_PARTICIPANT {
                    return Err(WorldError::Invariant);
                }
                value = value
                    .checked_add(intent.delta)
                    .ok_or(WorldError::Overflow)?;
            }
            Ok(Candidate {
                version: self.version + 1,
                value,
            })
        }

        fn publish(&mut self, candidate: Self::Candidate) -> Self::Receipt {
            self.version = candidate.version;
            self.value = candidate.value;
            WorldReceipt {
                version: self.version,
                value: self.value,
            }
        }
    }

    fn cause() -> ExternalCause {
        ExternalCause::new(TEST_CAUSE_ID, CauseKind::ExternalInput, 7, 3, [0xc5; 32])
    }

    fn policy(fail: bool) -> TestPolicy<'static> {
        TestPolicy {
            id: TEST_POLICY_ID,
            version: TEST_POLICY_VERSION,
            queries: &LAYER_QUERY,
            max_intents: 1,
            fail,
        }
    }

    fn participants(version: u64) -> [ParticipantVersion; 1] {
        [ParticipantVersion::new(TEST_PARTICIPANT, version)]
    }

    #[test]
    fn empty_production_registry_rejects_before_any_query_or_world_stage() {
        let source = Source::new();
        let port = CortexReadPort::bind(&source).unwrap();
        let cause = cause();
        let participants = participants(0);
        let request = AdmissionRequest::new(
            TEST_POLICY_ID,
            TEST_POLICY_VERSION,
            &cause,
            port.binding(),
            &participants,
        );
        let registry = EmptyPolicyRegistry::<Intent>::new();
        let authority = TestCauseAuthority { registered: true };
        let mut world = TestWorld::initial();
        let before = world;
        let mut workspace = AdmissionWorkspace::try_with_capacities(1, 1).unwrap();

        assert_eq!(
            admit(
                &port,
                request,
                &registry,
                &authority,
                &mut world,
                &mut workspace,
            ),
            Err(AdmissionError::UnknownPolicy)
        );
        assert_eq!(source.observations.get(), 0);
        assert_eq!(world, before);
        assert!(workspace.is_clear());

        let manifest = include_str!("../Cargo.toml");
        assert!(manifest.contains("cortex-port"));
        assert!(!manifest.contains("orthad-core"));
    }

    #[test]
    fn synthetic_test_policy_commits_one_staged_world_candidate() {
        let source = Source::new();
        let port = CortexReadPort::bind(&source).unwrap();
        let cause = cause();
        let participants = participants(0);
        let request = AdmissionRequest::new(
            TEST_POLICY_ID,
            TEST_POLICY_VERSION,
            &cause,
            port.binding(),
            &participants,
        );
        let policy = policy(false);
        let registry = OneRegistry { policy: &policy };
        let authority = TestCauseAuthority { registered: true };
        let mut world = TestWorld::initial();
        let mut workspace = AdmissionWorkspace::try_with_capacities(1, 1).unwrap();

        let receipt = admit(
            &port,
            request,
            &registry,
            &authority,
            &mut world,
            &mut workspace,
        )
        .unwrap();
        assert_eq!(receipt.policy_id(), TEST_POLICY_ID);
        assert_eq!(receipt.policy_version(), TEST_POLICY_VERSION);
        assert_eq!(receipt.cause_id(), TEST_CAUSE_ID);
        assert_eq!(receipt.orthad_binding(), port.binding());
        assert_eq!(receipt.participant_count(), 1);
        assert_eq!(receipt.intent_count(), 1);
        assert_eq!(
            receipt.world_receipt(),
            &WorldReceipt {
                version: 1,
                value: 15
            }
        );
        assert_eq!(
            world,
            TestWorld {
                version: 1,
                value: 15,
                reject: false
            }
        );
        assert_eq!(source.observations.get(), 1);
        assert!(workspace.is_clear());
    }

    #[test]
    fn policy_version_and_cause_registration_fail_before_queries() {
        let source = Source::new();
        let port = CortexReadPort::bind(&source).unwrap();
        let cause = cause();
        let participants = participants(0);
        let policy = policy(false);
        let registry = OneRegistry { policy: &policy };
        let mut world = TestWorld::initial();
        let before = world;
        let mut workspace = AdmissionWorkspace::try_with_capacities(1, 1).unwrap();

        let wrong_version = AdmissionRequest::new(
            TEST_POLICY_ID,
            PolicyVersion::new(2),
            &cause,
            port.binding(),
            &participants,
        );
        assert_eq!(
            admit(
                &port,
                wrong_version,
                &registry,
                &TestCauseAuthority { registered: true },
                &mut world,
                &mut workspace,
            ),
            Err(AdmissionError::PolicyVersionMismatch)
        );

        let request = AdmissionRequest::new(
            TEST_POLICY_ID,
            TEST_POLICY_VERSION,
            &cause,
            port.binding(),
            &participants,
        );
        assert_eq!(
            admit(
                &port,
                request,
                &registry,
                &TestCauseAuthority { registered: false },
                &mut world,
                &mut workspace,
            ),
            Err(AdmissionError::UnregisteredCause)
        );
        assert_eq!(source.observations.get(), 0);
        assert_eq!(world, before);
        assert!(workspace.is_clear());
    }

    #[test]
    fn malformed_policy_declarations_fail_closed() {
        let source = Source::new();
        let port = CortexReadPort::bind(&source).unwrap();
        let cause = cause();
        let participants = participants(0);
        let policy = TestPolicy {
            id: TEST_POLICY_ID,
            version: TEST_POLICY_VERSION,
            queries: &DUPLICATE_QUERIES,
            max_intents: 1,
            fail: false,
        };
        let registry = OneRegistry { policy: &policy };
        let mut world = TestWorld::initial();
        let before = world;
        let mut workspace = AdmissionWorkspace::try_with_capacities(2, 1).unwrap();
        let request = AdmissionRequest::new(
            TEST_POLICY_ID,
            TEST_POLICY_VERSION,
            &cause,
            port.binding(),
            &participants,
        );

        assert_eq!(
            admit(
                &port,
                request,
                &registry,
                &TestCauseAuthority { registered: true },
                &mut world,
                &mut workspace,
            ),
            Err(AdmissionError::InvalidPolicyDescriptor(
                DescriptorFault::DuplicateQueryDeclaration
            ))
        );
        assert_eq!(source.observations.get(), 0);
        assert_eq!(world, before);
    }

    #[test]
    fn stale_orthad_identity_fails_before_queries() {
        let source = Source::new();
        let port = CortexReadPort::bind(&source).unwrap();
        let cause = cause();
        let participants = participants(0);
        let policy = policy(false);
        let registry = OneRegistry { policy: &policy };
        let authority = TestCauseAuthority { registered: true };
        let mut world = TestWorld::initial();
        let mut workspace = AdmissionWorkspace::try_with_capacities(1, 1).unwrap();

        let stale_version = ReadBinding::new(BigNat::try_from_u64(44).unwrap(), [0x45; 32]);
        let request = AdmissionRequest::new(
            TEST_POLICY_ID,
            TEST_POLICY_VERSION,
            &cause,
            &stale_version,
            &participants,
        );
        assert_eq!(
            admit(
                &port,
                request,
                &registry,
                &authority,
                &mut world,
                &mut workspace,
            ),
            Err(AdmissionError::StaleOrthadVersion)
        );

        let stale_fingerprint = ReadBinding::new(BigNat::try_from_u64(45).unwrap(), [0x46; 32]);
        let request = AdmissionRequest::new(
            TEST_POLICY_ID,
            TEST_POLICY_VERSION,
            &cause,
            &stale_fingerprint,
            &participants,
        );
        assert_eq!(
            admit(
                &port,
                request,
                &registry,
                &authority,
                &mut world,
                &mut workspace,
            ),
            Err(AdmissionError::StaleOrthadFingerprint)
        );
        assert_eq!(source.observations.get(), 0);
        assert_eq!(world, TestWorld::initial());
    }

    #[test]
    fn participant_guards_fail_before_queries_or_world_stage() {
        let source = Source::new();
        let port = CortexReadPort::bind(&source).unwrap();
        let cause = cause();
        let policy = policy(false);
        let registry = OneRegistry { policy: &policy };
        let authority = TestCauseAuthority { registered: true };
        let mut world = TestWorld::initial();
        let before = world;
        let mut workspace = AdmissionWorkspace::try_with_capacities(1, 1).unwrap();

        let cases = [
            (&[][..], AdmissionError::ParticipantsMissing),
            (
                &[ParticipantVersion::new(ParticipantId::new(0), 0)][..],
                AdmissionError::ParticipantsNotCanonical,
            ),
            (
                &[
                    ParticipantVersion::new(ParticipantId::new(2), 0),
                    ParticipantVersion::new(ParticipantId::new(1), 0),
                ][..],
                AdmissionError::ParticipantsNotCanonical,
            ),
            (
                &[
                    ParticipantVersion::new(ParticipantId::new(1), 0),
                    ParticipantVersion::new(ParticipantId::new(1), 1),
                ][..],
                AdmissionError::ParticipantsNotCanonical,
            ),
        ];
        for (malformed, expected) in cases {
            let request = AdmissionRequest::new(
                TEST_POLICY_ID,
                TEST_POLICY_VERSION,
                &cause,
                port.binding(),
                malformed,
            );
            assert_eq!(
                admit(
                    &port,
                    request,
                    &registry,
                    &authority,
                    &mut world,
                    &mut workspace,
                ),
                Err(expected)
            );
        }

        assert_eq!(source.observations.get(), 0);
        assert_eq!(world, before);
        assert!(workspace.is_clear());
    }

    #[test]
    fn provisioning_policy_and_world_failures_publish_nothing() {
        let source = Source::new();
        let port = CortexReadPort::bind(&source).unwrap();
        let cause = cause();
        let participants = participants(0);
        let authority = TestCauseAuthority { registered: true };
        let mut world = TestWorld::initial();
        let before = world;

        let good_policy = policy(false);
        let good_registry = OneRegistry {
            policy: &good_policy,
        };
        let request = AdmissionRequest::new(
            TEST_POLICY_ID,
            TEST_POLICY_VERSION,
            &cause,
            port.binding(),
            &participants,
        );
        let mut no_observations = AdmissionWorkspace::try_with_capacities(0, 1).unwrap();
        assert_eq!(
            admit(
                &port,
                request,
                &good_registry,
                &authority,
                &mut world,
                &mut no_observations,
            ),
            Err(AdmissionError::ObservationCapacity {
                required: 1,
                provisioned: 0,
            })
        );

        let mut no_intents = AdmissionWorkspace::try_with_capacities(1, 0).unwrap();
        assert_eq!(
            admit(
                &port,
                request,
                &good_registry,
                &authority,
                &mut world,
                &mut no_intents,
            ),
            Err(AdmissionError::IntentCapacity {
                required: 1,
                provisioned: 0,
            })
        );

        let failing_policy = policy(true);
        let failing_registry = OneRegistry {
            policy: &failing_policy,
        };
        let mut workspace = AdmissionWorkspace::try_with_capacities(1, 1).unwrap();
        assert_eq!(
            admit(
                &port,
                request,
                &failing_registry,
                &authority,
                &mut world,
                &mut workspace,
            ),
            Err(AdmissionError::Policy(PolicyFault::InvariantViolation))
        );

        world.reject = true;
        assert_eq!(
            admit(
                &port,
                request,
                &good_registry,
                &authority,
                &mut world,
                &mut workspace,
            ),
            Err(AdmissionError::World(WorldError::Invariant))
        );
        assert_eq!(world.version, before.version);
        assert_eq!(world.value, before.value);
        assert!(workspace.is_clear());
    }

    #[test]
    fn deterministic_replay_produces_identical_world_and_receipt() {
        let source_left = Source::new();
        let source_right = Source::new();
        let port_left = CortexReadPort::bind(&source_left).unwrap();
        let port_right = CortexReadPort::bind(&source_right).unwrap();
        let cause = cause();
        let participants = participants(0);
        let request_left = AdmissionRequest::new(
            TEST_POLICY_ID,
            TEST_POLICY_VERSION,
            &cause,
            port_left.binding(),
            &participants,
        );
        let request_right = AdmissionRequest::new(
            TEST_POLICY_ID,
            TEST_POLICY_VERSION,
            &cause,
            port_right.binding(),
            &participants,
        );
        let policy = policy(false);
        let registry = OneRegistry { policy: &policy };
        let authority = TestCauseAuthority { registered: true };
        let mut world_left = TestWorld::initial();
        let mut world_right = TestWorld::initial();
        let mut workspace_left = AdmissionWorkspace::try_with_capacities(1, 1).unwrap();
        let mut workspace_right = AdmissionWorkspace::try_with_capacities(1, 1).unwrap();

        let left = admit(
            &port_left,
            request_left,
            &registry,
            &authority,
            &mut world_left,
            &mut workspace_left,
        )
        .unwrap();
        let right = admit(
            &port_right,
            request_right,
            &registry,
            &authority,
            &mut world_right,
            &mut workspace_right,
        )
        .unwrap();
        assert_eq!(left, right);
        assert_eq!(world_left, world_right);
    }
}
