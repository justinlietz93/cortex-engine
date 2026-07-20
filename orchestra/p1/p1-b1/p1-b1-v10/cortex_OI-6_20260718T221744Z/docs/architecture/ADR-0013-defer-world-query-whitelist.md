# ADR-0013: Defer a global world-query whitelist

**Status:** Accepted, proposal deferred  
**Date:** 2026-07-18

## Context

Fable proposes an initial global whitelist of layer counts, fingerprints, and
selected relation queries. No ratified world use case currently establishes
that list, and a fingerprint is not a semantic replacement for exact content.

## Decision

No global whitelist is adopted. ADR-0007 requires each approved world-admission
policy to declare the minimal exact queries it consumes. The registry remains
empty until a concrete domain mapping and replay fixtures are ratified.

A future shared capability profile may be proposed after at least two approved
policies demonstrate a stable common surface.

## Required evidence

- A named world operation and its deterministic mapping rationale.
- Minimal query declaration with exact types and version semantics.
- Replay, stale-observation, and compatibility behavior.
- Proof that the query set cannot mutate or advance Orthad.

## Negative controls

- Reject undeclared queries and unknown policy identifiers.
- Reject stale state versions and altered fingerprints.
- Reject direct primitive-letter, host-time, and scheduler-order inputs.
- Confirm that adding an unrelated query cannot change policy output.
