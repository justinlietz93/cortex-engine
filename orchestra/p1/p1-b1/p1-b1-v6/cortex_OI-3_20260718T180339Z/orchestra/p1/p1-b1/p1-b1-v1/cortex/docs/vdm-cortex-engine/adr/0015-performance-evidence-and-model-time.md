---
title: ADR 0015 Performance Evidence And Model Time
status: draft
owner: runtime-core
source_authority: cortex-example/qbl-engine-cp12/reports/benchmark_cp12.txt
summary: Requires workload-specific performance evidence while preventing host throughput from redefining endogenous model progression.
---

# ADR 0015: Performance Evidence Without Model-Time Substitution

## Status

Accepted as target benchmark policy. An equal-work VDM Cortex benchmark does not
yet exist.

## Context

Current Cortex evidence reports approximately tens of nanoseconds for primitive
custody operations, low microseconds for local Phase/world commits, and several
microseconds for bounded multi-participant frontiers. Retained VDM evidence
reports multi-second intervals for a mature 5,000-neuron Python runtime.

The gap is architecturally meaningful, but those workloads are not equivalent.
The target engine must add native Void dynamics, entity topology, walkers,
causal reducers, and sensorimotor consequences.

## Decision

Performance claims SHALL name the exact semantic workload and preserve model
time independently of host throughput.

Required benchmark layers are:

- Phase custody primitive;
- single-entity VDM transition;
- walker-edge-neuron transaction;
- bounded active-frontier transition;
- topology create/retire transaction;
- sensorimotor closed-loop transaction;
- persistence encode/decode;
- reference versus packed connectome equivalence workload.

## Invariants

- Faster execution permits more host headroom, not a different causal law.
- Benchmark iteration count is not model time.
- Results include machine, compiler, flags, source identity, capacities, active
  participants, allocations, and state/effect checksums.
- Latency claims report distributions for integrated workloads.
- Active-frontier scaling is measured against increasing inactive capacity.
- Correctness and negative controls run before performance measurements.
- Telemetry overhead is measured separately from causal transition cost.

## Current evidence statement

The CP12 benchmarks prove that the underlying transaction and custody machinery
can be extremely fast. They do not yet prove the throughput of a complete VDM
entity world.

## Acceptance gate

The first persuasive comparison runs the same admitted sparse VDM fixture in the
Python reference and VDM Cortex implementation, verifies accepted equivalence,
and reports causal work separately from logging and host pacing.

