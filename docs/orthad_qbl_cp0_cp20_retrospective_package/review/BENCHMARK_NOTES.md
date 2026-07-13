# Benchmark interpretation notes

The figures use Acer target logs from CP5, CP8, and CP10-CP20. CP17 uses the corrected CP17.1 run. Missing checkpoints are not interpolated.

The trend chart is directional rather than statistical. Each checkpoint run is a single observed host measurement and may vary with thermal state, CPU frequency, background activity, compiler details, and archive timestamps.

Scenario benchmarks are intentionally not normalized against one another. They include different amounts of setup, fingerprinting, snapshot work, participant count, and replay bookkeeping. They answer "what did this complete proof harness cost?" rather than "what is the isolated production hot path?"

The strongest performance conclusion is architectural: primitive latency stayed in the same order of magnitude while higher-level costs accumulated in explicit transaction, persistence, and scenario layers. The kernel did not become slower merely because the worldgraph became richer.
