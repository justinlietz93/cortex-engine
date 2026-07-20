# Orthad multilayer execution bundle

This is an unversioned execution bundle built from the accepted v21 finite laws.
It generalizes the v21 `old + active` data type to an arbitrary finite ordered
stack of completed layers plus one active layer.

Run:

```bash
python3 orthad_multilayer_execution.py --l-events 2 --output run.json
```

The included run executes from accepted `Xi_2` through the second internally
selected `L` and performs exact relation, embedding, chart, and transfer checks
at every step.

Included result:

```text
222/222 checks PASS
second L at primitive step 45
completed layer point counts: 11, 20
new active seed point count: 2
old-block embedding residual: 0
chart count residual: 0
transfer inverse residual: 0
transfer naturality residual: 0
```
