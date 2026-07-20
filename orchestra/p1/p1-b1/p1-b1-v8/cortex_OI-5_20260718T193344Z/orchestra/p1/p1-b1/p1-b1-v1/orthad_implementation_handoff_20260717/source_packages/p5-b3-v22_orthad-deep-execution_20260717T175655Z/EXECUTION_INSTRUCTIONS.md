# Execution instructions

```bash
cd p5-b3-v22_orthad-deep-execution_20260717T175655Z

# Compile and execute one billion exact ticks
gcc -O3 -std=c11 -Wall -Wextra -Werror native/orthad_deep_runner.c -o native/orthad_deep_runner
./native/orthad_deep_runner 1000000000 outputs/L_CHECKPOINTS_local.csv \
  > outputs/DEEP_RUN_1B_local.json \
  2> outputs/DEEP_RUN_1B_local_PERFORMANCE.json

# Re-run all package checks
python scripts/verify_package.py
```

The notebook is self-contained and can be executed from a clean kernel.
