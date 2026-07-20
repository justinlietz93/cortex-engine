---
title: ADR 0005 Atomic Multi Entity Transactions
status: draft
owner: runtime-core
source_authority: cortex-example/qbl-engine-cp12/docs/ADR-0033-BOUNDED-REGIONAL-ACTIVE-FRONTIER.md
summary: Requires complete atomic commit across every entity participating in a VDM interaction.
---

# ADR 0005: Atomic Multi-Entity Transactions

## Status

Accepted as target architecture. VDM-specific intent kinds remain open.

## Context

A walker encounter may alter walker custody, neuron custody, edge custody,
topology, and an external effect. Immediate mutation can expose a partial world
if any later validation fails.

## Decision

A VDM interaction SHALL stage every participating entity transition and shared
topology consequence before publishing any result.

```text
validate identities and expected versions
  -> canonicalize admitted causes
  -> stage native Phase/VDM entity transitions
  -> stage typed topology and effect intents
  -> validate complete commit plan
  -> publish every participant or none
```

## Invariants

- Each causal field has one owner and one commit point.
- Expected versions are checked before mutation.
- Failed Phase, VDM, topology, or capacity validation leaves all participants unchanged.
- Canonical order depends on stable identities, not container addresses or worker timing.
- Disjoint frontiers commute when they share no entities or mutation targets.
- A transient primitive receipt cannot dispatch entity behavior.
- Effects become externally visible only after authoritative state commits.

## Initial transaction fixture

The first target transaction contains:

- one walker entity;
- one encountered edge entity;
- one endpoint neuron entity;
- one explicit admitted encounter cause;
- zero or more staged local observations;
- no external semantic shortcut.

## Acceptance gate

Fault injection at every stage must prove complete rollback, while permutations
of equivalent cause order produce identical committed state and receipts.

