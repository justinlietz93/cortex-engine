Rust 1.77 target validation passes with no warnings. CP0–CP20 regression and all three offline validation suites pass. OI-3 accepted. Proceed with OI-4.


(base) justin@justin-Aspire-A315-24P:/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z$ cd orthad-engine

rustc --version
cargo test --workspace --all-targets
cargo test --workspace --doc
rustc 1.77.0 (aedd173a2 2024-03-17)
   Compiling orthad-arithmetic v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/orthad-engine/crates/orthad-arithmetic)
   Compiling orthad-core v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/orthad-engine/crates/orthad-core)
    Finished test [unoptimized + debuginfo] target(s) in 2.66s
     Running unittests src/lib.rs (target/debug/deps/orthad_arithmetic-44bcaa75c3663606)

running 4 tests
test tests::big_endian_encoding_has_no_layout_leakage ... ok
test tests::arbitrary_width_add_mul_and_divide ... ok
test tests::binary_gcd_and_exact_division_are_canonical ... ok
test tests::gaussian_rational_normalizes_and_rotates_exactly ... ok

test result: ok. 4 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/lib.rs (target/debug/deps/orthad_core-53cc045e8408efe3)

running 35 tests
test persistence::tests::dirty_word_padding_is_rejected_even_after_rehash ... ok
test persistence::tests::malformed_versions_lengths_fingerprints_and_components_are_rejected ... ok
test persistence::tests::recomputed_hashes_cannot_admit_semantic_word_corruption ... ok
test persistence::tests::cold_snapshot_constructor_validates_before_publication ... ok
test persistence::tests::corrupt_restore_is_atomic_and_retry_succeeds ... ok
test sha256::tests::standard_vectors ... ok
test tests::all_six_components_publish_one_committed_tick ... ok
test persistence::tests::corrupt_and_cross_cell_snapshots_fail_closed ... ok
test persistence::tests::independent_residency_does_not_create_shared_cadence ... ok
test persistence::tests::cp12_prefix_is_unchanged_and_legacy_only_is_explicit ... ok
test tests::completed_layers_remain_exact_across_active_b_and_q ... ok
test persistence::tests::residency_evict_restore_executes_no_tick ... ok
test persistence::tests::restore_preserves_every_exact_query_surface ... ok
test tests::failure_after_every_candidate_stage_publishes_nothing ... ok
test tests::first_b_uses_the_immutable_pre_tick_pair ... ok
test tests::first_l_and_post_l_updates_match_v19_v21 ... ok
test tests::first_q_rotates_the_complete_active_axis ... ok
test tests::initial_canonical_encoding_is_locked ... ok
test tests::negative_view_substitutes_are_observably_wrong ... ok
test tests::provisioning_failure_consumes_nothing_and_retry_self_emits_the_same_b ... ok
test tests::queries_are_order_independent_and_publish_no_state ... ok
test tests::query_errors_never_collapse_into_false_membership ... ok
test tests::canonical_checkpoint_fingerprints_match_the_independent_reference ... ok
test tests::repeated_coordinates_retain_distinct_layer_identity ... ok
test tests::runner_batching_changes_no_executed_prefix ... ok
test persistence::tests::destroy_load_continue_matches_uninterrupted_execution ... ok
test tests::stale_observations_and_corrupted_points_are_rejected ... ok
test word::tests::cp4_packing_is_retained_exactly ... ok
test tests::second_l_preserves_the_ordered_completed_stack ... ok
test tests::exact_word_storage_has_no_zero_codes_in_the_live_prefix ... ok
test tests::chart_and_transfer_queries_are_exact_typed_inverses ... ok
test persistence::tests::snapshot_golden_roundtrips_are_locked ... ok
test tests::exact_point_and_relation_queries_exhaust_finite_checkpoints ... ok
test tests::relation_images_map_every_endpoint_factorwise ... ok
test tests::exact_custody_matches_the_accepted_10000_tick_oracle ... ok

test result: ok. 35 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 4.11s

   Compiling orthad-arithmetic v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/orthad-engine/crates/orthad-arithmetic)
   Compiling orthad-core v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/orthad-engine/crates/orthad-core)
    Finished test [unoptimized + debuginfo] target(s) in 0.85s
   Doc-tests orthad-arithmetic

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests orthad-core

running 2 tests
test crates/orthad-core/src/lib.rs - (line 6) - compile fail ... ok
test crates/orthad-core/src/lib.rs - (line 15) - compile fail ... ok

test result: ok. 2 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.11s

(base) justin@justin-Aspire-A315-24P:/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/orthad-engine$ cd ../qbl-engine-cp20
make check
cargo test --workspace

cd ..
python3 offline-dev-validation/oi1_reference.py
python3 offline-dev-validation/oi2_view_reference.py
python3 offline-dev-validation/oi3_persistence_reference.py
make: Warning: File 'Makefile' has modification time 5871 s in the future
mkdir -p build
cc -c -fPIC asm/x86_64/qbl_b_u64.S -o build/qbl_b_u64.o
cc -c -fPIC asm/x86_64/qbl_inspect_u64.S -o build/qbl_inspect_u64.o
cc -c -fPIC asm/x86_64/qbl_step_u64.S -o build/qbl_step_u64.o
cc -c -fPIC asm/x86_64/qbl_step_wide_v0.S -o build/qbl_step_wide_v0.o
./scripts/audit_kernel_object.sh build/qbl_b_u64.o
PASS: no undefined symbols, external calls, or syscalls
symbols: qbl_b_u64 qbl_kernel_abi_version qbl_kernel_pair_align qbl_kernel_pair_size qbl_kernel_pair_u_offset qbl_kernel_pair_v_offset 
./scripts/audit_kernel_object.sh build/qbl_inspect_u64.o
PASS: no undefined symbols, external calls, or syscalls
symbols: qbl_inspect_u64 qbl_kernel_inspection_align qbl_kernel_inspection_can_b_offset qbl_kernel_inspection_candidate_product_hi_offset qbl_kernel_inspection_candidate_product_lo_offset qbl_kernel_inspection_can_q_offset qbl_kernel_inspection_capacity_exponent_offset qbl_kernel_inspection_current_product_hi_offset qbl_kernel_inspection_current_product_lo_offset qbl_kernel_inspection_global_position_offset qbl_kernel_inspection_next_u_offset qbl_kernel_inspection_next_v_offset qbl_kernel_inspection_phase_positions_offset qbl_kernel_inspection_primitive_offset qbl_kernel_inspection_reason_offset qbl_kernel_inspection_size qbl_kernel_inspection_terminal_position_offset qbl_kernel_inspect_state_align qbl_kernel_inspect_state_domain_offset qbl_kernel_inspect_state_local_position_offset qbl_kernel_inspect_state_quarter_turns_offset qbl_kernel_inspect_state_size qbl_kernel_inspect_state_u_offset qbl_kernel_inspect_state_v_offset 
./scripts/audit_kernel_object.sh build/qbl_step_u64.o
PASS: no undefined symbols, external calls, or syscalls
internal assembly calls: 7
symbols: qbl_kernel_orthad_axis_align qbl_kernel_orthad_axis_current_product_hi_offset qbl_kernel_orthad_axis_current_product_lo_offset qbl_kernel_orthad_axis_flags_offset qbl_kernel_orthad_axis_origin_product_hi_offset qbl_kernel_orthad_axis_origin_product_lo_offset qbl_kernel_orthad_axis_phase_quadrant_offset qbl_kernel_orthad_axis_size qbl_kernel_orthad_local_state_align qbl_kernel_orthad_local_state_axes_offset qbl_kernel_orthad_local_state_axis_capacity_offset qbl_kernel_orthad_local_state_axis_count_offset qbl_kernel_orthad_local_state_domain_offset qbl_kernel_orthad_local_state_local_position_offset qbl_kernel_orthad_local_state_quarter_turns_offset qbl_kernel_orthad_local_state_size qbl_kernel_orthad_local_state_u_offset qbl_kernel_orthad_local_state_v_offset qbl_kernel_retained_state_align qbl_kernel_retained_state_domain_offset qbl_kernel_retained_state_local_position_offset qbl_kernel_retained_state_quarter_turns_offset qbl_kernel_retained_state_size qbl_kernel_retained_state_u_offset qbl_kernel_retained_state_v_offset qbl_kernel_retained_state_word_bytes_offset qbl_kernel_retained_state_word_capacity_offset qbl_kernel_retained_state_word_length_offset qbl_kernel_transition_after_capacity_exponent_offset qbl_kernel_transition_after_global_position_offset qbl_kernel_transition_after_phase_positions_offset qbl_kernel_transition_after_product_hi_offset qbl_kernel_transition_after_product_lo_offset qbl_kernel_transition_align qbl_kernel_transition_before_capacity_exponent_offset qbl_kernel_transition_before_global_position_offset qbl_kernel_transition_before_phase_positions_offset qbl_kernel_transition_before_product_hi_offset qbl_kernel_transition_before_product_lo_offset qbl_kernel_transition_primitive_offset qbl_kernel_transition_reason_offset qbl_kernel_transition_size qbl_kernel_transition_state_changed_offset qbl_ranges_overlap_internal qbl_step_orthad_local_u64 qbl_step_record_u64 qbl_step_u64 
./scripts/audit_kernel_object.sh build/qbl_step_wide_v0.o
PASS: no undefined symbols, external calls, or syscalls
internal assembly calls: 5
symbols: qbl_step_wide_v0 
./scripts/audit_snapshot_schema.sh
PASS: snapshot schema contains custody + retained Orthad only
forbidden persistent history fields: absent
./scripts/audit_world_authority.sh .
PASS: world-core has no imported QBL/Xi scheduler or persistent word dependency
PASS: no-work and inert world-admission boundaries are present
./scripts/audit_local_causality.sh .
PASS: local cells advance only from admitted work; no global cadence is imported
PASS: B/Q/L remains a transient receipt and has no gameplay interpretation
PASS: production coupled state contains no persistent primitive word
./scripts/audit_hierarchical_causality.sh .
PASS: cross-cell coordination is version-guarded, staged, and atomic
PASS: coordination IDs are scoped evidence, not a global simulation tick
PASS: coordinator admits work but never selects or dispatches B/Q/L
./scripts/audit_active_frontier.sh .
PASS: bounded active frontiers are version-guarded, canonicalized, staged, and atomic
PASS: inactive cells remain outside the transaction working set
PASS: regional coordination admits work without selecting or dispatching B/Q/L
./scripts/audit_wide_storage.sh .
PASS: wide pair/product storage is caller-provisioned and allocation-free
PASS: provisioning demand is advisory and authoritative state remains rollback-safe
./scripts/audit_cell_persistence.sh .
PASS: combined snapshots contain one local Phase/world cell and no primitive word
PASS: cells are independently streamable without a regional or world-wide save barrier
PASS: provisioning slack and lookup buckets are reconstructed rather than retained as semantic history
./scripts/audit_effect_pipeline.sh .
PASS: render/audio/stream effects are version-tagged observational records
PASS: stale presentation results are discarded without simulation authority
PASS: effect pipeline has no global tick or QBL primitive-dispatch surface
./scripts/audit_completion_stream.sh .
PASS: only registered stream-request effects admit completion events
PASS: completion records retain stable identities and source versions, not machine-local addresses or timing
PASS: external arrival order is replayable and admission IDs remain stream-scoped
./scripts/audit_streamed_slice.sh .
PASS: streamed-zone slice connects local causes, world intents, effects, and completions
PASS: completion admission alone has no simulation mutation authority
PASS: QBL remains locally selected with no global tick or primitive dispatcher
./scripts/audit_zone_traversal.sh .
PASS: two-zone traversal stages source and destination Phase/world cells and publishes both or neither
PASS: destination completion is version-gated while source remains independently active
PASS: each participant self-selects B/Q/L with no global tick or external primitive dispatch
./scripts/audit_return_journey.sh .
PASS: an empty origin can be snapshotted, evicted, and restored without advancing simulation
PASS: the active zone continues independently while the origin is nonresident
PASS: return handoff stages both autonomous Phase/world participants and publishes both or neither
./scripts/audit_route_custody.sh .
PASS: bounded route custody retains each zone independently and permits empty nonactive eviction
PASS: adjacent handoff is version-guarded, pair-atomic, and locally QBL-autonomous
PASS: residency operations have no simulation cadence or primitive-selection authority
./scripts/audit_graph_custody.sh .
PASS: bounded adjacency graphs canonicalize stable scoped edges independent of input order
PASS: admitted edge handoff is version-guarded, pair-atomic, and locally QBL-autonomous
PASS: inactive branches retain independent residency without simulation cadence authority
./scripts/audit_multi_graph_occupancy.sh .
PASS: multiple stable traveler identities retain explicit node occupancy
PASS: node and edge claims resolve same-edge conflicts by canonical stable traveler order
PASS: accepted handoffs publish pair-locally without a graph-wide scheduler
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude -c native/reference/qbl_reference.c -o build/qbl_reference.o
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude native/tests/test_cp0_cp1.c build/qbl_b_u64.o build/qbl_reference.o -o build/test_cp0_cp1
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude native/tests/test_cp2.c build/qbl_inspect_u64.o build/qbl_reference.o -o build/test_cp2
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude native/tests/test_cp3.c build/qbl_inspect_u64.o build/qbl_step_u64.o build/qbl_reference.o -o build/test_cp3
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude native/tests/test_cp4.c build/qbl_step_u64.o build/qbl_reference.o -o build/test_cp4
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude native/tests/test_cp5.c build/qbl_step_u64.o build/qbl_reference.o -o build/test_cp5
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude -fPIC -c native/persistence/qbl_snapshot.c -o build/qbl_snapshot.o
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude native/tests/test_cp6.c build/qbl_step_u64.o build/qbl_snapshot.o -o build/test_cp6
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude -c native/world/world_core_v0.c -o build/world_core_v0.o
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude native/tests/test_cp7.c build/world_core_v0.o -o build/test_cp7
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude -c native/world/phase_world_cell_v0.c -o build/phase_world_cell_v0.o
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude native/tests/test_cp8.c build/phase_world_cell_v0.o build/world_core_v0.o build/qbl_step_u64.o -o build/test_cp8
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude -c native/world/phase_causal_pair_v0.c -o build/phase_causal_pair_v0.o
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude native/tests/test_cp9.c build/phase_causal_pair_v0.o build/phase_world_cell_v0.o build/world_core_v0.o build/qbl_step_u64.o -o build/test_cp9
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude -c native/world/phase_causal_region_v0.c -o build/phase_causal_region_v0.o
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude native/tests/test_cp10.c build/phase_causal_region_v0.o build/phase_world_cell_v0.o build/world_core_v0.o build/qbl_step_u64.o -o build/test_cp10
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude -c native/world/phase_wide_v0.c -o build/phase_wide_v0.o
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude -c native/reference/qbl_wide_reference.c -o build/qbl_wide_reference.o
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude native/tests/test_cp11.c build/phase_wide_v0.o build/qbl_step_wide_v0.o build/qbl_wide_reference.o build/phase_world_cell_v0.o build/world_core_v0.o build/qbl_step_u64.o -o build/test_cp11
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude -fPIC -c native/persistence/phase_cell_snapshot_v1.c -o build/phase_cell_snapshot_v1.o
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude native/tests/test_cp12.c build/phase_cell_snapshot_v1.o build/phase_wide_v0.o build/qbl_step_wide_v0.o build/world_core_v0.o -o build/test_cp12
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude -c native/world/phase_effect_pipeline_v0.c -o build/phase_effect_pipeline_v0.o
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude native/tests/test_cp13.c build/phase_effect_pipeline_v0.o -o build/test_cp13
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude -c native/world/phase_completion_stream_v0.c -o build/phase_completion_stream_v0.o
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude native/tests/test_cp14.c build/phase_completion_stream_v0.o -o build/test_cp14
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude -c native/world/phase_streamed_slice_v0.c -o build/phase_streamed_slice_v0.o
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude native/tests/test_cp15.c build/phase_streamed_slice_v0.o build/phase_completion_stream_v0.o build/phase_effect_pipeline_v0.o build/phase_wide_v0.o build/qbl_step_wide_v0.o build/world_core_v0.o -o build/test_cp15
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude -c native/world/phase_zone_traversal_v0.c -o build/phase_zone_traversal_v0.o
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude native/tests/test_cp16.c build/phase_zone_traversal_v0.o build/phase_completion_stream_v0.o build/phase_effect_pipeline_v0.o build/phase_wide_v0.o build/qbl_step_wide_v0.o build/world_core_v0.o -o build/test_cp16
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude -c native/world/phase_return_journey_v0.c -o build/phase_return_journey_v0.o
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude native/tests/test_cp17.c build/phase_return_journey_v0.o build/phase_zone_traversal_v0.o build/phase_cell_snapshot_v1.o build/phase_completion_stream_v0.o build/phase_effect_pipeline_v0.o build/phase_wide_v0.o build/qbl_step_wide_v0.o build/world_core_v0.o -o build/test_cp17
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude -c native/world/phase_route_custody_v0.c -o build/phase_route_custody_v0.o
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude native/tests/test_cp18.c build/phase_route_custody_v0.o build/phase_cell_snapshot_v1.o build/phase_wide_v0.o build/qbl_step_wide_v0.o build/world_core_v0.o -o build/test_cp18
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude -c native/world/phase_graph_custody_v0.c -o build/phase_graph_custody_v0.o
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude native/tests/test_cp19.c build/phase_graph_custody_v0.o build/phase_cell_snapshot_v1.o build/phase_wide_v0.o build/qbl_step_wide_v0.o build/world_core_v0.o -o build/test_cp19
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude -c native/world/phase_multi_graph_v0.c -o build/phase_multi_graph_v0.o
cc -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude native/tests/test_cp20.c build/phase_multi_graph_v0.o build/phase_cell_snapshot_v1.o build/phase_wide_v0.o build/qbl_step_wide_v0.o build/world_core_v0.o -o build/test_cp20
build/test_cp0_cp1
exhaustive ordered-pair cases: 524800
u64 corridor successful steps before overflow: 91
PASS CP0 ABI + CP1 balanced-refinement kernel
build/test_cp2
inspection boundary trace: BQQBBBQBQBBQBBLB
exhaustive CP2 inspection cases: 786240
deterministic generated CP2 cases: 250000
PASS CP2 primitive admission inspection
build/test_cp3
CP3 exhaustive differential states: 386880
CP3 generated differential states: 250000
CP3 canonical trace: BQQBBBQBQBBQBBL then B -> (89,144)
CP3 no-cadence control: transition 64 is B; L occurs at 15 and 45
PASS CP3 atomic primitive custody transition
build/test_cp4
CP4 canonical packed word: 69 65 96 35 (15 primitives)
CP4 generated differential states: 300000
CP4 64-prefix replay: PASS; transition 64 remains B
PASS: CP4 exact packed primitive-word custody
build/test_cp5
CP5 differential local-Orthad states: 55800
CP5 canonical local Orthad: first axis latches i/4895
CP5 trace independence: PASS
CP5 wordless snapshot continuation: PASS
PASS CP5 transient primitive -> retained local Orthad mutation
build/test_cp6
CP6 deterministic native snapshot prefixes: 81
CP6 canonical sizes: transition15=176 transition45=216 bytes
CP6 destroy/load continuation: transition45 + 19 == transition64
CP6 corruption/truncation/failure atomicity: PASS
PASS CP6 canonical wordless snapshot and restoration
build/test_cp7
CP7 canonical cause ordering: PASS
CP7 fixed-capacity SoA identity and generation: PASS
CP7 atomic validation/commit and no-work behavior: PASS
CP7 additive wide fold and explicit rejection: PASS
CP7 Xi world-admission port: NOT_DERIVED and inert
PASS CP7 one-zone world-core skeleton
build/test_cp8
CP8 no-work local cell stability: PASS
CP8 joint Phase+world commit: PASS
CP8 world-fault and phase-fault rollback: PASS
CP8 independent local progression depths: PASS
CP8 primitive receipt has no gameplay interpretation: PASS
PASS CP8 local-causal Phase world transaction
build/test_cp9
CP9 pair no-work stability: PASS
CP9 canonical two-cell commit with autonomous B/Q: PASS
CP9 participant fault rolls back both cells: PASS
CP9 stale-version rejection precedes local mutation: PASS
CP9 participant-order invariance and scoped coordination IDs: PASS
PASS CP9 hierarchical causal pair coordination
build/test_cp10
CP10 regional no-work stability: PASS
CP10 four-cell autonomous B/Q/B/L frontier: PASS
CP10 canonical participant ordering: PASS
CP10 stale/fault rollback across entire frontier: PASS
CP10 disjoint frontier commutativity: PASS
CP10 inactive-cell isolation and duplicate rejection: PASS
PASS CP10 bounded regional active-frontier transaction
build/test_cp11
CP11 assembly/reference wide differential through 623 transitions: PASS
CP11 deterministic limb demands at 155/313/469 and max exhaustion at 624: PASS
CP11 u64-to-wide retry commits the original cause exactly once: PASS
CP11 retained Orthad products extend beyond u128: PASS
CP11 regional provisioning failure rolls back the complete frontier: PASS
PASS CP11 fixed-width exhaustion and wide retained storage
build/test_cp12
CP12 combined wide Phase/world snapshot roundtrip: PASS
CP12 destroy/load/continue equivalence through 520 commits: PASS
CP12 corruption/truncation rejection and decode atomicity: PASS
CP12 valid-checksum semantic corruption rejection: PASS
CP12 independent cell streaming without regional save barrier: PASS
CP12 wordless local receipt with no global tick/coordinator state: PASS
PASS CP12 combined local-cell persistence
build/test_cp13
CP13 canonical immutable effect ordering: PASS
CP13 source-region and source-cell version tags: PASS
CP13 stale presentation result discard without simulation mutation: PASS
CP13 future-version result remains pending: PASS
CP13 render/audio/stream records share one deterministic pipeline: PASS
CP13 capacity and invalid-effect failure atomicity: PASS
PASS CP13 version-tagged presentation effect pipeline
build/test_cp14
CP14 stream-effect registration boundary: PASS
CP14 exact source-version inheritance without address retention: PASS
CP14 external arrival order and deterministic replay: PASS
CP14 duplicate completion idempotence: PASS
CP14 mismatch and capacity failure atomicity: PASS
CP14 scoped admission IDs with no global cadence: PASS
PASS CP14 deterministic impure-completion admission stream
build/test_cp15
CP15 streamed-zone bootstrap emits one versioned asset request: PASS
CP15 completion admission alone has no simulation authority: PASS
CP15 stale completion cannot activate an advanced local cell: PASS
CP15 activation world fault rolls back Phase and preserves retry: PASS
CP15 duplicate activation is exactly-once and idempotent: PASS
CP15 complete streamed-world slice replays deterministically: PASS
PASS CP15 narrow playable streamed-world data slice
build/test_cp16
CP16 completion admission leaves both simulation cells unchanged: PASS
CP16 source remains locally active while destination streaming is pending: PASS
CP16 atomic actor handoff preserves health and stable traveler identity: PASS
CP16 stale destination completion rejects before either handoff mutation: PASS
CP16 provisioning fault rolls back both cells and retries the same completion: PASS
CP16 duplicate handoff is exactly-once and deterministic replay matches: PASS
PASS CP16 two-zone streamed traversal transaction
build/test_cp17
CP17 empty origin snapshot and eviction leave active simulation unchanged: PASS
CP17 active zone continues while origin is nonresident: PASS
CP17 restore reproduces exact origin Phase/world state: PASS
CP17 corrupt snapshot rejection is atomic: PASS
CP17 explicit return handoff preserves health and stable traveler identity: PASS
CP17 provisioning fault rolls back both cells and retries the same return cause: PASS
CP17 duplicate return is idempotent and deterministic replay matches: PASS
PASS CP17 evictable origin and deterministic return journey
build/test_cp18
CP18 bounded route advances with nonactive members nonresident: PASS
CP18 stale guard and nonparticipant isolation: PASS
CP18 corrupt retained-slot snapshot rejection is atomic: PASS
CP18 provisioning fault rolls back route and retries same cause: PASS
CP18 duplicate handoff idempotence and deterministic replay: PASS
PASS CP18 retained multi-zone route custody
build/test_cp19
CP19 branching graph advances while inactive branches are nonresident: PASS
CP19 edge input order canonicalizes to stable scoped edge admission: PASS
CP19 nonedge and stale guards precede pair mutation; nonparticipants stay isolated: PASS
CP19 corrupt retained-node snapshot rejection is atomic: PASS
CP19 provisioning fault rolls back graph and retries the same edge cause: PASS
CP19 duplicate handoff idempotence, graph validation, and deterministic replay: PASS
PASS CP19 branching route graph custody
build/test_cp20
CP20 deterministic same-edge conflict selects the stable traveler key: PASS
CP20 winning handoff publishes only its source/destination pair: PASS
CP20 disjoint pair-local claims commute without a graph-wide scheduler: PASS
CP20 node and edge ownership is explicit while admitted claims are pending: PASS
CP20 provisioning failure preserves the claimed pair and retries exactly once: PASS
CP20 empty-node retention, corrupt restore atomicity, duplicate idempotence, and replay: PASS
PASS CP20 bounded multi-traveler graph occupancy
make: warning:  Clock skew detected.  Your build may be incomplete.
   Compiling qbl-abi v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/qbl-abi)
   Compiling qbl-kernel v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/qbl-kernel)
   Compiling world-core v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/world-core)
   Compiling phase-effects v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-effects)
   Compiling phase-completions v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-completions)
   Compiling qbl-reference v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/qbl-reference)
   Compiling qbl-persistence v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/qbl-persistence)
   Compiling phase-completions-cli v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-completions-cli)
   Compiling world-cli v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/world-cli)
   Compiling phase-effects-cli v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-effects-cli)
   Compiling phase-wide v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-wide)
   Compiling phase-world v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-world)
   Compiling qbl-cli v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/qbl-cli)
   Compiling phase-region v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-region)
   Compiling phase-causal v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-causal)
   Compiling phase-cell-persistence v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-cell-persistence)
   Compiling phase-traversal v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-traversal)
   Compiling phase-slice v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-slice)
   Compiling phase-causal-cli v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-causal-cli)
   Compiling phase-traversal-cli v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-traversal-cli)
   Compiling phase-slice-cli v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-slice-cli)
   Compiling phase-region-cli v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-region-cli)
   Compiling phase-graph v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-graph)
   Compiling phase-return v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-return)
   Compiling phase-route v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-route)
   Compiling phase-multigraph v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-multigraph)
   Compiling phase-wide-cli v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-wide-cli)
   Compiling phase-cell-cli v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-cell-cli)
   Compiling phase-route-cli v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-route-cli)
   Compiling phase-graph-cli v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-graph-cli)
   Compiling phase-return-cli v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-return-cli)
   Compiling phase-multigraph-cli v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-multigraph-cli)
   Compiling phase-world-cli v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z/qbl-engine-cp20/crates/phase-world-cli)
    Finished `test` profile [unoptimized + debuginfo] target(s) in 6.74s
     Running unittests src/lib.rs (target/debug/deps/phase_causal-0d0aaa9a1cd6e8aa)

running 7 tests
test tests::coordination_ids_are_scoped_not_global ... ok
test tests::no_work_preserves_cells_and_coordinator ... ok
test tests::pair_commit_preserves_local_qbl_autonomy ... ok
test tests::second_participant_fault_rolls_back_both ... ok
test tests::stale_version_rejects_before_any_local_step ... ok
test tests::participant_argument_order_does_not_change_result ... ok
test tests::unrelated_cell_is_not_touched ... ok

test result: ok. 7 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/main.rs (target/debug/deps/phase_causal_cli-0ce694c7d9f1ca05)

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/main.rs (target/debug/deps/phase_cell_cli-ff399f40ea169d8a)

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/lib.rs (target/debug/deps/phase_cell_persistence-32b488d26218a1a1)

running 8 tests
test tests::empty_slot_defaults_are_canonical ... ok
test tests::snapshot_contains_no_word_or_global_coordination_state ... ok
test tests::decoded_spare_capacity_is_not_authoritative ... ok
test tests::independent_cell_snapshot_needs_no_region_barrier ... ok
test tests::combined_snapshot_roundtrip_and_continue ... ok
test tests::native_fixture_is_byte_exact ... ok
test tests::atomic_file_replace_and_process_style_resume ... ok
test tests::every_single_byte_corruption_is_rejected ... ok

test result: ok. 8 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.14s

     Running unittests src/lib.rs (target/debug/deps/phase_completions-cd1a885d88286a20)

running 8 tests
test tests::admission_ids_are_stream_scoped ... ok
test tests::admitted_completion_inherits_exact_source_version ... ok
test tests::arrival_order_is_replayed_exactly ... ok
test tests::duplicate_completion_is_idempotent ... ok
test tests::journal_capacity_failure_is_atomic ... ok
test tests::mismatched_completion_is_atomic ... ok
test tests::only_stream_requests_are_registered ... ok
test tests::replay_sequence_mismatch_is_atomic ... ok

test result: ok. 8 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/main.rs (target/debug/deps/phase_completions_cli-853916b8a139299a)

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/lib.rs (target/debug/deps/phase_effects-b60fe3799bf334f7)

running 7 tests
test tests::canonical_order_is_input_permutation_invariant ... ok
test tests::capacity_failure_is_atomic ... ok
test tests::future_effect_remains_pending ... ok
test tests::fresh_effect_is_ready ... ok
test tests::pipeline_has_no_qbl_or_simulation_mutation_surface ... ok
test tests::source_versions_are_scoped_versions ... ok
test tests::stale_effect_is_discarded_without_simulation_authority ... ok

test result: ok. 7 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/main.rs (target/debug/deps/phase_effects_cli-1c46dce4b5296434)

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/lib.rs (target/debug/deps/phase_graph-d151ada290fe15ff)

running 6 tests
test tests::edge_input_order_canonicalizes ... ok
test tests::nonedge_and_stale_guards_precede_mutation ... ok
test tests::corrupt_snapshot_rejection_is_atomic ... ok
test tests::duplicate_and_replay_are_deterministic ... ok
test tests::branching_graph_advances_with_inactive_branches_nonresident ... ok
test tests::provisioning_fault_rolls_back_and_retries_same_edge_cause ... ok

test result: ok. 6 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/main.rs (target/debug/deps/phase_graph_cli-0dfb6d1a4ee1fb8b)

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/lib.rs (target/debug/deps/phase_multigraph-d4dc3851b5abfe00)

running 5 tests
test tests::node_claim_blocks_overlapping_work ... ok
test tests::disjoint_claims_commute ... ok
test tests::same_edge_conflict_uses_stable_traveler_key ... ok
test tests::duplicate_and_corrupt_snapshot_are_atomic ... ok
test tests::provisioning_failure_preserves_claim_for_retry ... ok

test result: ok. 5 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/main.rs (target/debug/deps/phase_multigraph_cli-3ebc0237cc927d73)

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/lib.rs (target/debug/deps/phase_region-7e16f7d1b5c5287d)

running 7 tests
test tests::duplicate_participant_is_rejected ... ok
test tests::disjoint_frontiers_commute_and_leave_inactive_cell_untouched ... ok
test tests::no_work_preserves_region_and_coordination_id ... ok
test tests::four_cell_frontier_preserves_each_local_qbl_choice ... ok
test tests::participant_fault_rolls_back_entire_frontier ... ok
test tests::stale_version_rejects_before_any_participant_steps ... ok
test tests::participant_argument_order_is_canonical ... ok

test result: ok. 7 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/main.rs (target/debug/deps/phase_region_cli-1f9332f0352d8c13)

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/lib.rs (target/debug/deps/phase_return-d7c5a81618e45f3a)

running 6 tests
test tests::corrupt_snapshot_rejection_is_atomic ... ok
test tests::duplicate_return_is_idempotent ... ok
test tests::origin_can_be_evicted_while_active_zone_continues ... ok
test tests::explicit_return_preserves_health_and_traveler_identity ... ok
test tests::deterministic_replay_reproduces_return_journey ... ok
test tests::provisioning_fault_rolls_back_and_retries_same_return_cause ... ok

test result: ok. 6 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/main.rs (target/debug/deps/phase_return_cli-4eadd7abb2b0ad32)

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/lib.rs (target/debug/deps/phase_route-8e1002917a90c811)

running 6 tests
test tests::duplicate_handoff_is_idempotent ... ok
test tests::corrupt_retained_slot_snapshot_rejection_is_atomic ... ok
test tests::stale_guard_precedes_pair_mutation_and_nonparticipant_is_untouched ... ok
test tests::deterministic_replay_reproduces_route_custody ... ok
test tests::bounded_route_advances_with_nonactive_members_nonresident ... ok
test tests::provisioning_fault_rolls_back_route_and_retries_same_cause ... ok

test result: ok. 6 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/main.rs (target/debug/deps/phase_route_cli-5e9aea1dfddc4fae)

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/lib.rs (target/debug/deps/phase_slice-1ad6dd86308ada9a)

running 6 tests
test tests::complete_streamed_zone_round_trip_is_playable ... ok
test tests::completion_alone_has_no_simulation_authority ... ok
test tests::deterministic_replay_reproduces_complete_slice ... ok
test tests::duplicate_activation_is_idempotent ... ok
test tests::world_fault_rolls_back_phase_and_preserves_completion_for_retry ... ok
test tests::stale_completion_cannot_activate_advanced_cell ... ok

test result: ok. 6 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/main.rs (target/debug/deps/phase_slice_cli-610fbea811ed37b0)

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/lib.rs (target/debug/deps/phase_traversal-3dfe1d061694db57)

running 5 tests
test tests::duplicate_traversal_is_idempotent ... ok
test tests::deterministic_replay_reproduces_both_cells_and_transfer_receipt ... ok
test tests::source_can_advance_while_destination_loads_and_traversal_remains_valid ... ok
test tests::stale_destination_completion_rejects_before_either_cell_mutates ... ok
test tests::destination_provisioning_fault_rolls_back_source_and_retries_same_completion ... ok

test result: ok. 5 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/main.rs (target/debug/deps/phase_traversal_cli-f283e672be9cd1a6)

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/lib.rs (target/debug/deps/phase_wide-09122c3c871e2ad0)

running 2 tests
test tests::provisioning_retry_is_exactly_once ... ok
test tests::regional_provisioning_fault_rolls_back_every_participant ... ok

test result: ok. 2 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/main.rs (target/debug/deps/phase_wide_cli-476059ea0c8082ca)

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/lib.rs (target/debug/deps/phase_world-a5fc409d6bed70a2)

running 7 tests
test tests::active_axis_is_nonzero_when_l_is_committed ... ok
test tests::local_cells_accumulate_independent_progression_depths ... ok
test tests::one_local_cause_commits_phase_and_world_once ... ok
test tests::phase_capacity_fault_prevents_world_commit ... ok
test tests::primitive_receipt_does_not_change_world_intent_meaning ... ok
test tests::world_fault_rolls_back_the_staged_phase ... ok
test tests::no_work_changes_neither_phase_nor_world ... ok

test result: ok. 7 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/main.rs (target/debug/deps/phase_world_cli-90fb4ccb94e75698)

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/lib.rs (target/debug/deps/qbl_abi-e0b1f91aa323e7ca)

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/main.rs (target/debug/deps/qbl_cli-330ee41bf378d08b)

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/lib.rs (target/debug/deps/qbl_kernel-173440400973b89f)

running 6 tests
test tests::canonical_cp3_trace_and_no_fixed_64_event ... ok
test tests::canonical_cp4_packed_history ... ok
test tests::native_wordless_snapshot_roundtrip ... ok
test tests::terminal_crossing_uses_current_anchor ... ok
test tests::transient_primitive_mutates_local_orthad_without_word ... ok
test tests::assembly_matches_reference_on_bounded_cp2_surface ... ok

test result: ok. 6 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.01s

     Running unittests src/lib.rs (target/debug/deps/qbl_persistence-49ade79a2ecf4b72)

running 6 tests
test tests::crc64_standard_vector ... ok
test tests::snapshot_at_45_continues_to_the_uninterrupted_64_state ... ok
test tests::spare_axis_capacity_is_not_authoritative_state ... ok
test tests::native_and_rust_codecs_are_byte_exact_for_prefixes ... ok
test tests::every_single_byte_corruption_is_rejected ... ok
test tests::atomic_file_replace_and_process_style_resume ... ok

test result: ok. 6 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.02s

     Running unittests src/lib.rs (target/debug/deps/qbl_reference-b93fb31ee8991ad5)

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/main.rs (target/debug/deps/world_cli-8c31cd2f53ac7c70)

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/lib.rs (target/debug/deps/world_core-4e480bf53676a39c)

running 10 tests
test tests::additive_health_uses_one_wide_fold_and_is_permutation_invariant ... ok
test tests::exclusive_conflict_faults_without_partial_mutation ... ok
test tests::canonical_input_permutations_produce_identical_worlds ... ok
test tests::intent_without_cause_is_a_fault_and_state_is_unchanged ... ok
test tests::full_zone_spawn_is_explicit_rejection_without_key_consumption ... ok
test tests::no_work_does_not_advance_state ... ok
test tests::stale_handle_is_invalid_after_slot_reuse ... ok
test tests::world_image_roundtrip_rebuilds_lookup_without_changing_semantics ... ok
test tests::xi_port_is_inert_and_not_derived ... ok
test tests::zone_key_is_collision_free_at_v0_bounds ... ok

test result: ok. 10 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests phase_causal

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests phase_cell_persistence

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests phase_completions

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests phase_effects

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests phase_graph

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests phase_multigraph

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests phase_region

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests phase_return

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests phase_route

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests phase_slice

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests phase_traversal

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests phase_wide

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests phase_world

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests qbl_abi

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests qbl_kernel

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests qbl_persistence

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests qbl_reference

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests world_core

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

{
  "baseline": "Orthad v1.3 and accepted v19-v22 recurrence",
  "canonical_fingerprints": {
    "tick_0": "24bbcb36a4eda650ff6473ea76a9bff846ea7cfa7964e41e09c9f407a54124c0",
    "tick_1": "be76b7600be159ee08ef83a32b121f84f5f9e23fd4f076a078e947406d205a9d",
    "tick_103": "d5ffc5daffb55e5e629667195da572e1877052b5edc4b6f9d7d20cc6389659f1",
    "tick_15": "f34ee2ff5278b6cf72ca5a7f676766e04b3cfbab9a91dcab08a0cab17b388c51",
    "tick_16": "a9f92bd388b12e490cac16cfb5927dab368de046fed63c8482991ea6ae9d9aea",
    "tick_17": "ed727e0e632ab009a8e12204b338fe91767e2b8e3d4e1da4d4000a6f39857c14",
    "tick_2": "a1f5e0a2263d073004a61f8555a8fd2418999f0138c4a612e30f7bd09efd4d97",
    "tick_45": "78e8ed0ddd13c8d80180fab6901f37fd5ee1d840e19949537c9b583ede80f43c"
  },
  "checks_passed": 12,
  "checks_total": 12,
  "computed_verdict": "PASS",
  "failed_checks": [],
  "ticks_10000": {
    "A": 9,
    "counts": {
      "B": 5903,
      "L": 9,
      "Q": 4088
    },
    "j": 4098,
    "k": 1031,
    "quarter_turns": 4088,
    "u_magnitude_sha256": "692dbeae709515d6a8252c19c4e281109f0377627439488926d672a7c1dde263",
    "v_magnitude_sha256": "807e1fe0ef76cf0124b3ffe56dcb55a8706b21ef657f4fb3f0aeaed848ed2157",
    "word_sha256": "4c2b050028237179f126f2e03504e7a3384daa7d9343bd81a80732a504cd132e"
  }
}
{
  "baseline": "ADR-0017 over Orthad v1.3 and accepted v19-v22 recurrence",
  "checks_passed": 11,
  "checks_total": 11,
  "computed_verdict": "PASS",
  "factorwise_relation_pairs_tick_45": 810,
  "failed_checks": [],
  "normalized_observation_records": 1937,
  "normalized_observation_sha256": "5bf1530d3ac7d6d362c87e7cac77386f927d98f95e3935776505e2febe307347",
  "queries_executed": 2101
}
{
  "baseline": "ADR-0018 over accepted OI-2",
  "checks_passed": 10,
  "checks_total": 10,
  "computed_verdict": "PASS",
  "failed_checks": [],
  "snapshot_bytes": {
    "tick_0": 266,
    "tick_103": 1184,
    "tick_15": 355,
    "tick_45": 562
  },
  "snapshot_sha256": {
    "tick_0": "d9330212f7f99668e19cd66a02621d7f0239b794ed895118fa3b086a5a5e237c",
    "tick_103": "4fca7559caac273f65a99435b6fcd2f247de9d455bfa2c031621d295ffe5be12",
    "tick_15": "9b8c0580451f1c1b493800e086c7fa7ba907ad0acd448de685753c5e9c70b7ca",
    "tick_45": "fd2dff3931d8af43c11cd187f6971e4fb4ef1ae377c102e26617cf2211060cb5"
  }
}
(base) justin@justin-Aspire-A315-24P:/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v6/cortex_OI-3_20260718T180339Z$
