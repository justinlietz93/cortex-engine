# Two-zone streamed traversal

The cross-zone handoff is a hierarchical local transaction, not a world tick.

The destination preload path owns a versioned source record. An impure shell may
finish the load at any wall-clock time, but its completion only becomes an
observational admitted record. It has no authority to move the actor or advance
Phase state.

The source cell is deliberately not frozen while the destination loads. The
completion is bound to the destination version, so unrelated source-local work
can continue. A destination-local change invalidates the completion because the
loaded data was requested for an older destination state.

At traversal, both complete cells are copied into staging storage. The source
cell autonomously performs one QBL/Orthad transition alongside actor despawn.
The destination cell autonomously performs its own transition alongside actor
spawn. The two primitive receipts may differ. Publication occurs only after both
world mutations and both Phase mutations succeed.

The stable `traveler_key` is distinct from local object keys. This preserves a
cross-zone gameplay identity without pretending that one zone-local storage key
is globally authoritative.
