# Build and verification instructions

## Exact calculation

```bash
python3 src/first_l_hierarchical_relation_grid.py
```

## Individual figures

```bash
python3 scripts/generate_figures.py
```

## Execute the notebook

```bash
jupyter nbconvert --to notebook --execute \
  notebooks/20260717T120659Z_First_L_Hierarchical_Relation_Grid_source.ipynb \
  --output 20260717T120659Z_First_L_Hierarchical_Relation_Grid_reexecuted.ipynb
```

## Validate claims and scope

```bash
python3 scripts/verify_package.py .
```

## Deterministic archive

```bash
python3 scripts/build_deterministic_zip.py \
  . \
  ../p5-b3-v21_first-l-hierarchical-relation-grid_20260717T120659Z.zip
```
