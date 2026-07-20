Rust 1.77 target validation passes with no warnings. OI-4 accepted. Proceed with OI-5.

(base) justin@justin-Aspire-A315-24P:/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v7/cortex_OI-4_20260718T185242Z$ cd orthad-engine

rustc --version
cargo test --workspace --all-targets
cargo test --workspace --doc
rustc 1.77.0 (aedd173a2 2024-03-17)
   Compiling orthad-arithmetic v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v7/cortex_OI-4_20260718T185242Z/orthad-engine/crates/orthad-arithmetic)
   Compiling orthad-read-contract v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v7/cortex_OI-4_20260718T185242Z/orthad-engine/crates/orthad-read-contract)
   Compiling cortex-port v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v7/cortex_OI-4_20260718T185242Z/orthad-engine/crates/cortex-port)
   Compiling orthad-core v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v7/cortex_OI-4_20260718T185242Z/orthad-engine/crates/orthad-core)
    Finished test [unoptimized + debuginfo] target(s) in 2.41s
     Running unittests src/lib.rs (target/debug/deps/cortex_port-41904c07f5b02550)

running 3 tests
test tests::bind_at_rejects_stale_version_and_fingerprint ... ok
test tests::bind_and_observe_preserve_the_exact_binding ... ok
test tests::source_substitution_fails_closed ... ok

test result: ok. 3 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/lib.rs (target/debug/deps/orthad_arithmetic-44bcaa75c3663606)

running 4 tests
test tests::arbitrary_width_add_mul_and_divide ... ok
test tests::big_endian_encoding_has_no_layout_leakage ... ok
test tests::binary_gcd_and_exact_division_are_canonical ... ok
test tests::gaussian_rational_normalizes_and_rotates_exactly ... ok

test result: ok. 4 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/lib.rs (target/debug/deps/orthad_core-e5c90a629242a30a)

running 40 tests
test cortex_port_tests::cortex_port_dependency_graph_has_no_execution_or_persistence_crate ... ok
test persistence::tests::cold_snapshot_constructor_validates_before_publication ... ok
test persistence::tests::corrupt_and_cross_cell_snapshots_fail_closed ... ok
test cortex_port_tests::cortex_queries_publish_no_state_and_execute_no_tick ... ok
test persistence::tests::corrupt_restore_is_atomic_and_retry_succeeds ... ok
test persistence::tests::dirty_word_padding_is_rejected_even_after_rehash ... ok
test persistence::tests::recomputed_hashes_cannot_admit_semantic_word_corruption ... ok
test cortex_port_tests::cortex_port_exposes_every_exact_oi2_query_at_one_binding ... ok
test persistence::tests::malformed_versions_lengths_fingerprints_and_components_are_rejected ... ok
test cortex_port_tests::cortex_bind_at_rejects_stale_version_and_fingerprint ... ok
test persistence::tests::independent_residency_does_not_create_shared_cadence ... ok
test sha256::tests::standard_vectors ... ok
test tests::all_six_components_publish_one_committed_tick ... ok
test persistence::tests::cp12_prefix_is_unchanged_and_legacy_only_is_explicit ... ok
test tests::completed_layers_remain_exact_across_active_b_and_q ... ok
test persistence::tests::residency_evict_restore_executes_no_tick ... ok
test persistence::tests::restore_preserves_every_exact_query_surface ... ok
test tests::canonical_checkpoint_fingerprints_match_the_independent_reference ... ok
test tests::failure_after_every_candidate_stage_publishes_nothing ... ok
test tests::first_b_uses_the_immutable_pre_tick_pair ... ok
test persistence::tests::destroy_load_continue_matches_uninterrupted_execution ... ok
test tests::first_q_rotates_the_complete_active_axis ... ok
test tests::initial_canonical_encoding_is_locked ... ok
test tests::negative_view_substitutes_are_observably_wrong ... ok
test tests::provisioning_failure_consumes_nothing_and_retry_self_emits_the_same_b ... ok
test tests::first_l_and_post_l_updates_match_v19_v21 ... ok
test tests::queries_are_order_independent_and_publish_no_state ... ok
test tests::query_errors_never_collapse_into_false_membership ... ok
test tests::exact_word_storage_has_no_zero_codes_in_the_live_prefix ... ok
test tests::repeated_coordinates_retain_distinct_layer_identity ... ok
test persistence::tests::snapshot_golden_roundtrips_are_locked ... ok
test tests::stale_observations_and_corrupted_points_are_rejected ... ok
test word::tests::cp4_packing_is_retained_exactly ... ok
test tests::chart_and_transfer_queries_are_exact_typed_inverses ... ok
test tests::runner_batching_changes_no_executed_prefix ... ok
test tests::second_l_preserves_the_ordered_completed_stack ... ok
test cortex_port_tests::query_cadence_cannot_change_an_explicitly_advanced_prefix ... ok
test tests::exact_point_and_relation_queries_exhaust_finite_checkpoints ... ok
test tests::relation_images_map_every_endpoint_factorwise ... ok
test tests::exact_custody_matches_the_accepted_10000_tick_oracle ... ok

test result: ok. 40 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 4.07s

     Running unittests src/lib.rs (target/debug/deps/orthad_read_contract-88f1cfff54a3d4a0)

running 3 tests
test tests::observation_rejects_query_value_substitution ... ok
test tests::binding_clone_retains_exact_identity ... ok
test tests::plus_and_minus_sources_remain_type_distinct ... ok

test result: ok. 3 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Compiling orthad-arithmetic v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v7/cortex_OI-4_20260718T185242Z/orthad-engine/crates/orthad-arithmetic)
   Compiling orthad-read-contract v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v7/cortex_OI-4_20260718T185242Z/orthad-engine/crates/orthad-read-contract)
   Compiling cortex-port v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v7/cortex_OI-4_20260718T185242Z/orthad-engine/crates/cortex-port)
   Compiling orthad-core v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v7/cortex_OI-4_20260718T185242Z/orthad-engine/crates/orthad-core)
    Finished test [unoptimized + debuginfo] target(s) in 1.01s
   Doc-tests cortex-port

running 3 tests
test crates/cortex-port/src/lib.rs - (line 13) - compile fail ... ok
test crates/cortex-port/src/lib.rs - (line 6) - compile fail ... ok
test crates/cortex-port/src/lib.rs - (line 22) - compile fail ... ok

test result: ok. 3 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.11s

   Doc-tests orthad-arithmetic

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests orthad-core

running 2 tests
test crates/orthad-core/src/lib.rs - (line 6) - compile fail ... ok
test crates/orthad-core/src/lib.rs - (line 15) - compile fail ... ok

test result: ok. 2 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.07s

   Doc-tests orthad-read-contract

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

(base) justin@justin-Aspire-A315-24P:/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v7/cortex_OI-4_20260718T185242Z/orthad-engine$
