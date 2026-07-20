# Version-tagged effect pipeline

The presentation pipeline observes committed simulation state. It never becomes
part of the authority that produced that state.

```text
Phase/world commit V
    -> RenderCommands(source=V)
    -> AudioCommands(source=V)
    -> StreamRequest(source=V)
```

A renderer or audio worker may finish after the source cell has already
advanced. The result is then discarded by comparing its retained source tag
against the current authoritative versions. No rollback of the simulation is
required and no stale output may feed back into QBL selection or world mutation.

The pipeline is intentionally not a global scheduler. Effect IDs are scoped
queue identities used for ordering and diagnostics. They are not simulation
time, world ticks, or causal authority.

Asset completion remains an impure-shell event. The shell returns a stable asset
or request identifier as a later admitted subsystem cause. Raw pointers, file
handles, and OS completion timestamps are not retained simulation state.
