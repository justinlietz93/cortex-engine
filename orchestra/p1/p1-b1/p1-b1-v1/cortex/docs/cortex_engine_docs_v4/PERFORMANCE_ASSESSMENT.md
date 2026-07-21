# Performance Assessment After Removing the RST Scheduler

## Verdict

The system still has a strong path to significant performance. The RST scheduler was not the source of that performance and removing it does not weaken the core design.

## Performance-bearing decisions that remain

1. **Packed struct-of-arrays state**
   - contiguous reads and writes;
   - reduced pointer chasing;
   - subsystem-specific hot fields.

2. **Fixed capacities and reusable buffers**
   - no allocator activity in steady-state authoritative work;
   - bounded latency and memory growth.

3. **Sparse worksets**
   - cost follows active entities, cells, edges, and unfinished work;
   - no required full-world scan for local changes.

4. **Typed staged mutation**
   - evaluators write contiguous intent buffers;
   - validation and commit can be batched and vectorized;
   - deterministic ordering does not require locks in the reference mode.

5. **Zone-local ownership**
   - bounded working sets;
   - direct neighbor exchange;
   - independent loading and eviction.

6. **Canonical packed persistence**
   - fast direct loads for compatible cache images;
   - no object graph reconstruction.

7. **Packed connectome target**
   - canonical edge records;
   - epoch-marked active sets;
   - removal of current cloning and tree allocation.

## Why removing the scheduler can improve performance

A forced world transition every host interval performs bookkeeping even when no causal state changed. A forced 4/64 lane schedule may also delay ready work or wake inactive subsystems.

The corrected model admits only real work and retains bounded cursors for unfinished work. This can reduce:

- empty transitions;
- lane checks and journal records with no semantic effect;
- polling of dormant zones;
- artificial event bursts at periodic boundaries;
- latency caused by waiting for an unrelated carry slot.

## What is not yet proved

No end-to-end implementation has yet demonstrated target-machine throughput. Performance claims must remain prospective until the benchmark bundle measures:

- transition latency percentiles;
- active-set scaling;
- allocations after warm-up;
- memory footprint;
- persistence bandwidth;
- zone transfer cost;
- connectome reference versus packed mode.

The current architecture is likely to be substantially faster and smaller than a general-purpose database/ECS stack for its intended workload, but that remains a benchmark claim rather than a completed result.
