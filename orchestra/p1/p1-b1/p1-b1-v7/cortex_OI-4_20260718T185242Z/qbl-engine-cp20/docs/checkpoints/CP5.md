# CP5: transient primitive and retained local Orthad mutation

## Purpose

Test the production-state rule that a selected primitive exists only for one atomic tick. Its lasting effect is the mutation it leaves in retained Orthad state. The primitive letter itself is not retained.

## Included behavior

- autonomous assembly selection under `B > Q > L`;
- same-call mutation of custody and the recovered active-axis descendant;
- exact local value represented as `i^phase * origin_product/current_product`;
- `B` changes the active ratio through the new pair product;
- `Q` advances the active phase quadrant;
- `L` latches the completed axis and appends an identity axis;
- primitive returned only in a disposable transition receipt;
- optional CP4 packed-word execution retained solely as an oracle.

## Excluded behavior

- production flat-word custody;
- reconstruction by rescanning previous letters;
- full primary-pairing recurrence;
- dual counter-oriented chart matrices;
- cross-chart transfer;
- terminal projection;
- a completeness claim for the local active-axis shorthand.

## Public interface

```c
uint32_t qbl_step_orthad_local_u64(
    qbl_orthad_local_state_u64 *state,
    qbl_transition_u64 *transition);
```

The caller may discard or overwrite `transition` immediately after observing it. The next call depends only on `state` and its axis storage.

## Acceptance tests

- first 15 steps latch axis 0 as `i/4895` and open axis 1 at identity;
- 64-step execution matches CP4 selection while retaining no word;
- trace deletion and corruption do not change future evolution;
- a 45-step wordless snapshot continues to the exact 64-step result;
- assembly and independent reference agree across 55,800 generated states;
- axis-capacity and coherence failures are atomic;
- CP0–CP4 regression suite remains green.

## Known limitations

The exact local active-axis kernel is CP5's historical pre-integration descendant. The full lifted object and pairing-first, dual-chart, directed-transfer construction are now complete and ready for exact post-CP20 integration; CP5 itself does not implement that later artifact.

## Next refinement

CP6 should preserve this wordless live-state rule while adding canonical persistence for custody plus retained Orthad components. Wide-pair work should be introduced without restoring a flat word as authoritative memory.
