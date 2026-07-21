use cortex_port::{CortexReadPort, ReadObservation, ReadQuery, ReadValue};
use cortex_world_admission::{
    admit, AdmissionPolicy, AdmissionRequest, AdmissionWorkspace, CauseAuthority, CauseId,
    CauseKind, ExternalCause, IntentSink, ParticipantId, ParticipantVersion, PolicyDescriptor,
    PolicyFault, PolicyId, PolicyInput, PolicyRegistry, PolicyVersion, WorldReducer,
};

use crate::{run_ticks, LiftedState, TickWorkspace};

const POLICY_ID: PolicyId = PolicyId::new(0x501);
const POLICY_VERSION: PolicyVersion = PolicyVersion::new(1);
const CAUSE_ID: CauseId = CauseId::new(0x502);
const PARTICIPANT_ID: ParticipantId = ParticipantId::new(0x503);
const QUERIES: [ReadQuery; 1] = [ReadQuery::LayerSummary];

fn run(ticks: usize) -> LiftedState {
    run_ticks(
        LiftedState::initial().unwrap(),
        ticks,
        &mut TickWorkspace::unbounded(),
    )
    .unwrap()
    .into_parts()
    .0
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
struct Intent {
    delta: u64,
}

struct TestPolicy;

impl AdmissionPolicy<Intent> for TestPolicy {
    fn descriptor(&self) -> PolicyDescriptor<'_> {
        PolicyDescriptor::new(POLICY_ID, POLICY_VERSION, &QUERIES, 1)
    }

    fn map(
        &self,
        input: PolicyInput<'_>,
        output: &mut IntentSink<'_, Intent>,
    ) -> Result<(), PolicyFault> {
        let completed = match input.observation(0).map(ReadObservation::value) {
            Some(ReadValue::LayerSummary(summary)) => summary.completed_count(),
            _ => return Err(PolicyFault::InvalidInput),
        };
        output.push(Intent { delta: completed })
    }
}

struct Registry;

impl PolicyRegistry<Intent> for Registry {
    fn resolve(&self, id: PolicyId) -> Option<&dyn AdmissionPolicy<Intent>> {
        if id == POLICY_ID {
            Some(&TestPolicy)
        } else {
            None
        }
    }
}

struct Authority;

impl CauseAuthority for Authority {
    fn is_registered(&self, cause: &ExternalCause) -> bool {
        cause.id() == CAUSE_ID
    }
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
struct Candidate {
    version: u64,
    value: u64,
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
struct Receipt {
    version: u64,
    value: u64,
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
struct World {
    version: u64,
    value: u64,
}

impl WorldReducer<Intent> for World {
    type Candidate = Candidate;
    type Receipt = Receipt;
    type Error = ();

    fn stage(
        &self,
        _cause: &ExternalCause,
        participants: &[ParticipantVersion],
        intents: &[Intent],
    ) -> Result<Self::Candidate, Self::Error> {
        if participants != [ParticipantVersion::new(PARTICIPANT_ID, self.version)]
            || intents.len() != 1
        {
            return Err(());
        }
        Ok(Candidate {
            version: self.version + 1,
            value: self.value + intents[0].delta,
        })
    }

    fn publish(&mut self, candidate: Self::Candidate) -> Self::Receipt {
        self.version = candidate.version;
        self.value = candidate.value;
        Receipt {
            version: self.version,
            value: self.value,
        }
    }
}

#[test]
fn real_exact_port_admission_changes_world_only_after_staging() {
    let state = run(45);
    let before_bytes = state.canonical_bytes().unwrap();
    let before_fingerprint = *state.fingerprint();
    let port = CortexReadPort::bind(&state).unwrap();
    let cause = ExternalCause::new(CAUSE_ID, CauseKind::DomainWork, 9, 12, [0x55; 32]);
    let participants = [ParticipantVersion::new(PARTICIPANT_ID, 0)];
    let request = AdmissionRequest::new(
        POLICY_ID,
        POLICY_VERSION,
        &cause,
        port.binding(),
        &participants,
    );
    let mut world = World {
        version: 0,
        value: 100,
    };
    let mut workspace = AdmissionWorkspace::try_with_capacities(1, 1).unwrap();

    let receipt = admit(
        &port,
        request,
        &Registry,
        &Authority,
        &mut world,
        &mut workspace,
    )
    .unwrap();
    assert_eq!(
        receipt.world_receipt(),
        &Receipt {
            version: 1,
            value: 102
        }
    );
    assert_eq!(
        world,
        World {
            version: 1,
            value: 102
        }
    );
    assert_eq!(state.canonical_bytes().unwrap(), before_bytes);
    assert_eq!(state.fingerprint(), &before_fingerprint);
    assert!(workspace.is_clear());

    let explicitly_advanced = state.tick(&mut TickWorkspace::unbounded()).unwrap();
    assert_eq!(
        explicitly_advanced.state().fingerprint(),
        run(46).fingerprint()
    );
}
