---
title: ADR 0012 Observation Effects And Telemetry
status: draft
owner: runtime-core
source_authority: docs/pages/architecture/sensorimotor_loop/glossary.md
summary: Separates committed effects and observational records from authoritative VDM entity custody.
---

# ADR 0012: Observation, Effects, And Telemetry

## Status

Accepted as target architecture. Detailed schemas remain planned.

## Context

The current runtime transports related facts through observations, converted
events, ADC folds, maps, metrics, snapshots, and logs. This can duplicate work
and accidentally turn a projection into feedback authority.

## Decision

The engine SHALL distinguish three products of a committed transaction:

| Product | Authority |
|---|---|
| Causal next state | Retained and able to affect continuation |
| Committed effect | Delivered externally after commit; any return is a new admitted cause |
| Observation/telemetry | Read-only evidence with no feedback authority |

Receipts may identify participating entities, before/after versions, accepted
intents, capacity outcomes, and bounded diagnostic values. They do not own state.

## Invariants

- Telemetry can be disabled without changing authoritative results.
- Logging backpressure cannot change transition admission or ordering.
- Observer and paired reafference analysis remain logging-only.
- A projection that later becomes causal must be promoted through a new ADR and custody owner.
- Wall timestamps are provenance, never model time.
- Dense analysis occurs only over immutable snapshots outside live transitions.
- One committed fact is not independently recomputed by several live metric owners.

## Consequences

- The current event bus may evolve into a bounded committed record stream.
- ADC, maps, SIE, and B1 require explicit classification rather than blanket removal.
- Compressed logging and offline conversion can evolve independently of causal storage.

## Acceptance gate

Run identical admitted causes with telemetry fully enabled and fully disabled;
authoritative snapshot hashes and effect identities must match.

