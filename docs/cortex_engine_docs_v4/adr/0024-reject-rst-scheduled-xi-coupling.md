# ADR 0024: Reject RST-Scheduled Xi Coupling

## Status

Accepted. Supersedes ADR 0018 and suspends the Xi-specific portions of ADRs 0015 and 0023.

## Context

The supplied executable advances a live word, changes kappa every four transitions, and carries every 64 transitions. Version 3 aligned the authoritative game cadence to this behavior and routed generation and connectome work through those boundaries.

The RST/live-word grammar has since been identified as an agent convenience rather than the true Phase Calculus or Xi transition law.

## Decision

Do not use the RST/live-word executable as world scheduling authority.

Keep world execution and Xi execution separate until the true Xi contract is derived. The world core advances only from explicitly admitted domain causes. Host cadence remains non-authoritative. Xi integration returns `NotDerived` in the reference build.

## Consequences

### Benefits

- removes an arbitrary 4/64 scheduler;
- prevents legacy scaffolding from becoming permanent world semantics;
- preserves the specialized data-engine implementation path;
- avoids generating canonical content from an unearned Xi law;
- permits event-driven and sparse execution without fake transitions.

### Costs

- prior Xi timelines and generator fixtures are no longer acceptance criteria;
- Xi-specific work suppression cannot yet be claimed;
- the first vertical slice must demonstrate the world core independently;
- lawful Xi integration waits for the newer proof package.

## Verification

- no normative source contains `carry_period_ticks` or `kappa_period_ticks`;
- no authoritative transition is created solely because a host timer fired;
- the legacy harness cannot mutate world state through production APIs;
- replay remains identical across host render/service rates;
- world-core benchmarks run with Xi disabled and report it as `not_yet_derived`.
