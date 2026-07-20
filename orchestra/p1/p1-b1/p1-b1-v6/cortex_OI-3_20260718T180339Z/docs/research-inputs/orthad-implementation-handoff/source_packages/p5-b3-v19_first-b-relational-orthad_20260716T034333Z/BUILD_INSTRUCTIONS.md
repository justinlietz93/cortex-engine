
# Build Instructions

## Execute the exact calculation

```bash
python3 src/first_b_relational_orthad.py
```

## Re-execute the notebook

```bash
jupyter nbconvert --to notebook --execute   notebooks/20260716T034333Z_First_B_Relational_Orthad_source.ipynb   --output 20260716T034333Z_First_B_Relational_Orthad_reexecuted.ipynb
```

## Build the deterministic archive

```bash
python3 scripts/build_deterministic_zip.py   .   ../p5-b3-v19_first-b-relational-orthad_20260716T034333Z.zip
```

The archive builder sorts all paths and assigns every member the same fixed ZIP
timestamp and permissions.
