# ADR-0020: Versioned world-admission mechanism

**Status:** Accepted  
**Date:** 2026-07-18

## Context

OI-4 exposes exact committed Orthad observations through a capability boundary
that cannot reach execution or persistence. ADR-0007 requires any later mapping
from those observations into world operations to be deterministic, versioned,
cause-bound, transactional, and separately ratified.

No concrete domain mapping has been approved. Implementing a gameplay meaning
for a lifted-state value would therefore exceed the current rule authority.
The lawful next step is to make the admission mechanism executable while
retaining the empty production registry required by ADR-0007 and ADR-0013.

## Decision

OI-5 adds the `cortex-world-admission` `no_std` crate. Its production dependency
graph is:

```text
cortex-world-admission
└── cortex-port
    └── orthad-read-contract
        └── orthad-arithmetic
```

It has no direct or transitive dependency on `orthad-core`, the runner,
persistence, residency, primitive receipts, or component ownership. It cannot
advance Orthad and cannot name or inspect a candidate primitive.

The mechanism requires each future policy to provide a stable nonzero policy
identifier and version, a fixed nonempty declaration of exact read queries,
and a positive maximum intent count. The policy receives only:

- one registered external cause;
- the observations produced for that exact declaration at one captured Orthad
  version and fingerprint; and
- a capacity-bounded intent sink.

The policy does not receive the Cortex port. It cannot issue undeclared or
data-dependent queries. The mechanism does not establish a global query
whitelist; every future production policy still requires its own declaration
and ADR.

An admission request identifies the exact policy version, external cause,
Orthad binding, and a nonempty, strictly ordered set of participant versions.
Admission validates, in fail-closed order:

1. the requested policy identity and version;
2. the policy descriptor and declared-query uniqueness;
3. the external cause and its registration;
4. the exact Orthad version and fingerprint captured by the read port;
5. participant validity and canonical ordering;
6. pre-provisioned observation and intent capacities;
7. every typed observation returned by the port;
8. deterministic policy evaluation; and
9. the complete candidate world state produced by the reducer.

The world reducer first stages and validates a candidate through an immutable
borrow. Publication is a separate infallible operation over that validated
candidate. A receipt is published only after the complete world candidate is
published. Every error clears the reusable workspace and publishes neither a
world change nor an Orthad change.

Host time, frame cadence, scheduler order, asset completion, and primitive
letters are absent from the admission inputs. Admission never requests a tick.
The only Orthad data it can consume are exact observations bound to the
request's committed version and fingerprint.

### Empty production registry

`EmptyPolicyRegistry` is the only production registry shipped by OI-5. It
resolves no policy. Synthetic policies, intents, and reducers exist only under
Rust test configuration and in the offline validation model. They demonstrate
the mechanism and are not architecture decisions, gameplay semantics, or
production mappings.

A future production policy must be authorized by a new ADR that supplies:

- a named domain operation and deterministic mapping rationale;
- a stable policy identifier and version;
- the minimal exact query declaration and typed intent schema;
- external-cause and participant-version semantics;
- replay fixtures and stale/corrupt negative controls; and
- evidence that the policy cannot advance Orthad or consume primitive, host
  time, or scheduler-order inputs.

Until that decision exists, M5 remains unclaimed. The empty registry is a
deliberate authority boundary, not missing Orthad mathematics.

## Consequences

- The world-admission transaction boundary is executable without inventing a
  domain mapping.
- A future policy cannot acquire Orthad execution authority through the
  admission dependency graph.
- Stale identity, unregistered cause, malformed participants, insufficient
  capacity, policy failure, and world validation failure publish nothing.
- ADR-0013 remains in force: no global query whitelist is silently adopted.
- OI-5 can be reviewed independently from any future M5 policy approval.

## Verification

- `cargo tree -p cortex-world-admission --edges normal` reaches only the
  read-only port, read contract, and exact arithmetic.
- The shipped production registry rejects every identifier before issuing a
  query or staging a world candidate.
- Compile-fail controls prove an admission request has no tick method and a
  policy input has no port or query method.
- Duplicate query declarations, unknown or mismatched policies, unregistered
  causes, stale versions, altered fingerprints, missing or noncanonical
  participants, and insufficient capacities fail closed.
- Policy and world-stage failures leave the world unchanged and clear the
  workspace.
- Replaying the same cause, binding, participants, observations, and policy
  produces the same intents, world state, and receipt.
- A real `LiftedState` integration test proves admission leaves the canonical
  Orthad bytes, fingerprint, version, and next explicitly executed operator
  prefix unchanged.
