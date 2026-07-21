Rust target validation passes. ADR-0017 is accepted. The previously reported dead_code warning for PrimitiveState::self_emitted_tick remains and must be corrected. Then proceed with the OI-2 implementation.


(base) justin@justin-Aspire-A315-24P:/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v4/cortex_OI-2_20260718T162657Z$ cd orthad-engine

cargo test --workspace --all-targets
cargo test --workspace --doc
   Compiling orthad-arithmetic v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v4/cortex_OI-2_20260718T162657Z/orthad-engine/crates/orthad-arithmetic)
   Compiling orthad-core v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v4/cortex_OI-2_20260718T162657Z/orthad-engine/crates/orthad-core)
    Finished test [unoptimized + debuginfo] target(s) in 1.36s
     Running unittests src/lib.rs (target/debug/deps/orthad_arithmetic-44bcaa75c3663606)

running 4 tests
test tests::big_endian_encoding_has_no_layout_leakage ... ok
test tests::arbitrary_width_add_mul_and_divide ... ok
test tests::binary_gcd_and_exact_division_are_canonical ... ok
test tests::gaussian_rational_normalizes_and_rotates_exactly ... ok

test result: ok. 4 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

     Running unittests src/lib.rs (target/debug/deps/orthad_core-53cc045e8408efe3)

running 14 tests
test sha256::tests::standard_vectors ... ok
test tests::first_b_uses_the_immutable_pre_tick_pair ... ok
test tests::first_q_rotates_the_complete_active_axis ... ok
test tests::initial_canonical_encoding_is_locked ... ok
test tests::failure_after_every_candidate_stage_publishes_nothing ... ok
test tests::provisioning_failure_consumes_nothing_and_retry_self_emits_the_same_b ... ok
test tests::all_six_components_publish_one_committed_tick ... ok
test tests::first_l_and_post_l_updates_match_v19_v21 ... ok
test word::tests::cp4_packing_is_retained_exactly ... ok
test tests::second_l_preserves_the_ordered_completed_stack ... ok
test tests::runner_batching_changes_no_executed_prefix ... ok
test tests::exact_word_storage_has_no_zero_codes_in_the_live_prefix ... ok
test tests::canonical_checkpoint_fingerprints_match_the_independent_reference ... ok
test tests::exact_custody_matches_the_accepted_10000_tick_oracle ... ok

test result: ok. 14 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 3.70s

   Compiling orthad-arithmetic v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v4/cortex_OI-2_20260718T162657Z/orthad-engine/crates/orthad-arithmetic)
   Compiling orthad-core v0.1.0 (/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v4/cortex_OI-2_20260718T162657Z/orthad-engine/crates/orthad-core)
warning: method `self_emitted_tick` is never used
   --> crates/orthad-core/src/state.rs:188:19
    |
34  | impl PrimitiveState {
    | ------------------- method in this implementation
...
188 |     pub(crate) fn self_emitted_tick(
    |                   ^^^^^^^^^^^^^^^^^
    |
    = note: `#[warn(dead_code)]` on by default

warning: `orthad-core` (lib) generated 1 warning
    Finished test [unoptimized + debuginfo] target(s) in 0.40s
   Doc-tests orthad-arithmetic

running 0 tests

test result: ok. 0 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.00s

   Doc-tests orthad-core

running 1 test
test crates/orthad-core/src/lib.rs - (line 6) - compile fail ... ok

test result: ok. 1 passed; 0 failed; 0 ignored; 0 measured; 0 filtered out; finished in 0.06s

(base) justin@justin-Aspire-A315-24P:/media/justin/IronWolf/git/cortex/orchestra/p1/p1-b1/p1-b1-v4/cortex_OI-2_20260718T162657Z/orthad-engine$
