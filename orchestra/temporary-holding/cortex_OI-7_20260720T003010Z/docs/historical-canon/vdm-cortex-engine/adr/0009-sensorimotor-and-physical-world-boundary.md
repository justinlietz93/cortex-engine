---
title: ADR 0009 Sensorimotor And Physical World Boundary
status: draft
owner: runtime-core
source_authority: docs/pages/architecture/sensorimotor_loop/glossary.md
summary: Couples the VDM connectome world to external physical worlds through explicit afferent, efferent, and reafferent packets.
---

# ADR 0009: Sensorimotor And Physical-World Boundary

## Status

Accepted as target architecture. Concrete route and packet schemas remain under
the existing sensorimotor roadmap.

## Context

The VDM connectome world and an external physical or simulated world have
different entities and invariants. Joining them through shared mutable state
would collapse the IO boundary and let devices author cognition.

The two worlds can nevertheless use the same causal architecture: stable
identity, admitted causes, retained custody, committed effects, and explicit
consequences.

## Decision

The physical world and VDM connectome world SHALL remain distinct authorities
coupled through explicit sensorimotor packets.

```text
physical event
  -> IO receptor packet
  -> transduction to fixed receptor basis
  -> admitted VDM cause
  -> committed VDM effect
  -> transduction to device basis
  -> physical actuation
  -> witnessed consequence
  -> reafferent admitted VDM cause
```

## Invariants

- `core/` remains device-agnostic.
- `io/` remains opaque to connectome internals.
- Transduction owns fixed device/index mappings, not learned semantics.
- UTE packets can introduce causes but cannot define model timing.
- UTD/effect delivery occurs only after commit.
- Reafference is explicit and identity-linked to the originating effect.
- Observer snapshots and paired telemetry remain non-authoritative.
- Device bases are bounded externally; internal skill is retained in the VDM world.

## Physics bridge

Phase Calculus may govern custody and lawful progression in both worlds without
requiring them to share entity types. The bridge is the admitted cause/effect
contract, not a common mutable object model.

## Acceptance gate

A closed-loop fixture must execute effect, witness, and reafference delivery with
stable identity while proving that changes in device latency or logging cadence
do not alter the VDM transition law.

