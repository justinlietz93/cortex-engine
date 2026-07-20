
# Build and verification instructions

## Exact calculation

```bash
python3 src/first_q_relational_orthad.py
```

## Individual figures

```bash
python3 scripts/generate_figures.py
```

## Re-execute notebook

```bash
jupyter nbconvert --to notebook --execute   notebooks/20260716T200311Z_First_Q_Relational_Orthad_source.ipynb   --output 20260716T200311Z_First_Q_Relational_Orthad_reexecuted.ipynb
```

## Evidence-class and scope validation

```bash
python3 scripts/verify_evidence_classes.py .
```

## Deterministic archive

```bash
python3 scripts/build_deterministic_zip.py   .   ../p5-b3-v20_first-q-relational-orthad-corrected_20260716T200311Z.zip
```
