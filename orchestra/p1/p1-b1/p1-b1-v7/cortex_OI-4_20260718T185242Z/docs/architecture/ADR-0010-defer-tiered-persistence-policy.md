# ADR-0010: Defer tiered persistence policy

**Status:** Accepted, proposal deferred  
**Date:** 2026-07-18

## Context

Fable proposes seed-replay, exact-checkpoint, and materialized-view tiers with a
per-cell policy. The estimates are useful, but restore costs, retained exact
content, and production depth distributions have not been validated in the new
engine.

## Decision

OI-3 will first implement one exact, versioned baseline snapshot under ADR-0005.
Tier 0/1/2 policy, geometric checkpoints, and automatic tier movement are not
authorized for production. Adoption requires a superseding ADR backed by exact
fixtures and measured workloads.

## Required evidence

- Size and restore latency at representative and adversarial depths.
- Exact continuation equivalence between every proposed tier transition.
- Bounded restore behavior or explicit operational limits for replay tiers.
- Compatibility with CP12 and independent CP17 residency.

## Negative controls

- Corrupt seed, tick count, boundary list, exact state, hash, and fingerprint.
- Restore under the wrong rule lock, cell identity, or snapshot version.
- Evict during a candidate tick and prove no partial publication.
- Demonstrate that restore, promotion, and demotion do not advance Orthad.
