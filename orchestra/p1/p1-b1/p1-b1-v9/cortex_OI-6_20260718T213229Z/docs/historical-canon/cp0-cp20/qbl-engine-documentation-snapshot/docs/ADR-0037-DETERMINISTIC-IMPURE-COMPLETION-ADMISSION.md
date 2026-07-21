# ADR-0037: deterministic impure-completion admission

## Status

Accepted for CP14.

## Context

CP13 emits immutable, version-tagged stream requests, but physical I/O
completion occurs outside the pure engine. Retaining raw addresses or consulting
completion time inside simulation logic would destroy portability and replay.
Ignoring completion order would also lose a real external input.

## Decision

Introduce a bounded completion stream that:

- registers only CP13 stream-request effect records;
- inherits source versions from those records;
- admits stable completion metadata from the shell;
- assigns stream-scoped admission IDs;
- retains exact arrival order for replay;
- treats exact duplicates as idempotent;
- rejects conflicting or unknown completions atomically;
- has no direct Phase, Orthad, or world mutation authority.

## Consequences

Logical streaming behavior is reproducible from the initial state, emitted
requests, and admitted completion stream. Physical I/O timing remains outside
the deterministic core. The engine does not claim bit-identical file mapping,
GPU residency, or hardware output.

The journal is explicit input evidence, not a permanent QBL primitive word and
not a global clock.
