# World Execution Contract v0

## Status

Normative for the specialized world data engine core.

## 1. No imported Xi scheduler

The world core does not advance Xi once per world transition and does not use RST word position, modulo-4 kappa, modulo-64 carry, corridor steps, or window latches as scheduling authority.

## 2. Host cadence is operational, not causal

Rendering, input sampling, telemetry, and service loops may run at configured host rates. Their wall-clock cadence does not enter authoritative world identity.

A physics subsystem may use an explicit fixed integration quantum when its numerical law requires one. That quantum belongs to the physics contract. It is not Xi and is not justified by RST grammar.

## 3. Authoritative transitions

An authoritative transition occurs from an explicit admitted cause:

- ordered external input;
- a due domain-local numerical integration step;
- a bounded boundary message;
- unfinished authoritative work with a retained cursor;
- a lawful subsystem event;
- a Xi event admitted only through the completed, versioned lifted-object/Orthad integration contract.

A transition may include several causes in one atomic commit. Cause order is canonical and recorded.

## 4. No-work behavior

If no authoritative cause is admitted, the world state does not advance merely to satisfy a scheduler. The host may continue rendering and polling without creating fake causal history.

## 5. Mutation custody

Subsystems evaluate immutable current state and emit bounded typed intents. Validation constructs a complete commit plan. No state, counter, subsystem root, or future Xi state becomes visible before the complete plan commits.

## 6. Deterministic replay

Replay is indexed by ordered authoritative transition records, not by assumed 4/64 Xi periods. Records contain the admitted causes, accepted intents, relevant subsystem versions, and resulting state digest.

## 7. Continuous processes

A continuous approximation must declare:

- integration quantum or error rule;
- accumulation type;
- rounding and saturation;
- catch-up policy;
- maximum admitted work;
- replay encoding.

No continuous process is silently reduced to a legacy Xi boundary.
