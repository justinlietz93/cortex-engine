use alloc::vec::Vec;

use orthad_arithmetic::{BigInt, BigNat, GaussianRational};

use crate::sha256::sha256;
use crate::{
    run_ticks, CandidateStage, ChartOrientation, CoreError, ExactObservation,
    ExactQuery, LayerRef, LiftedState, MinusPointRef, PlusPointRef, PointRef,
    Primitive, PrimitiveState, ProvisionedResource, QueryError, TickWorkspace,
    TransferDirection,
};

fn nat(value: u64) -> BigNat {
    BigNat::try_from_u64(value).unwrap()
}

fn point(real: i64, imaginary: i64, denominator: u64) -> GaussianRational {
    GaussianRational::try_new(
        BigInt::try_from_i64(real).unwrap(),
        BigInt::try_from_i64(imaginary).unwrap(),
        nat(denominator),
    )
    .unwrap()
}

fn run(ticks: usize) -> LiftedState {
    run_ticks(
        LiftedState::initial().unwrap(),
        ticks,
        &mut TickWorkspace::unbounded(),
    )
    .unwrap()
    .into_parts()
    .0
}

fn assert_binding<T>(observation: &ExactObservation<T>, state: &LiftedState) {
    observation.validate_binding(state).unwrap();
    assert_eq!(observation.state_version(), state.version());
    assert_eq!(observation.state_fingerprint(), state.fingerprint());
}

#[test]
fn initial_canonical_encoding_is_locked() {
    let state = LiftedState::initial().unwrap();
    assert_eq!(state.canonical_bytes().unwrap().len(), 111);
    assert_eq!(
        state.fingerprint(),
        &[
            0x24, 0xbb, 0xcb, 0x36, 0xa4, 0xed, 0xa6, 0x50,
            0xff, 0x64, 0x73, 0xea, 0x76, 0xa9, 0xbf, 0xf8,
            0x46, 0xea, 0x7c, 0xfa, 0x79, 0x64, 0xe4, 0x1e,
            0x09, 0xc9, 0xf4, 0x07, 0xa5, 0x41, 0x24, 0xc0,
        ]
    );
    state.validate().unwrap();
}

#[test]
fn canonical_checkpoint_fingerprints_match_the_independent_reference() {
    let checkpoints = [
        (1, "be76b7600be159ee08ef83a32b121f84f5f9e23fd4f076a078e947406d205a9d"),
        (2, "a1f5e0a2263d073004a61f8555a8fd2418999f0138c4a612e30f7bd09efd4d97"),
        (15, "f34ee2ff5278b6cf72ca5a7f676766e04b3cfbab9a91dcab08a0cab17b388c51"),
        (16, "a9f92bd388b12e490cac16cfb5927dab368de046fed63c8482991ea6ae9d9aea"),
        (17, "ed727e0e632ab009a8e12204b338fe91767e2b8e3d4e1da4d4000a6f39857c14"),
        (45, "78e8ed0ddd13c8d80180fab6901f37fd5ee1d840e19949537c9b583ede80f43c"),
        (103, "d5ffc5daffb55e5e629667195da572e1877052b5edc4b6f9d7d20cc6389659f1"),
    ];
    for (tick, expected) in checkpoints {
        assert_eq!(state_fingerprint(tick), hex_digest(expected));
    }
}

fn state_fingerprint(ticks: usize) -> [u8; 32] {
    *run(ticks).fingerprint()
}

#[test]
fn first_b_uses_the_immutable_pre_tick_pair() {
    let state = LiftedState::initial().unwrap();
    let before_fingerprint = *state.fingerprint();
    let outcome = state.tick(&mut TickWorkspace::unbounded()).unwrap();
    assert_eq!(outcome.receipt().primitive(), Primitive::B);
    assert_eq!(outcome.state().xi().u(), &nat(1));
    assert_eq!(outcome.state().xi().v(), &nat(2));

    let active = outcome.state().primary_relation().hierarchy().active();
    assert_eq!(active.point_count(), 3);
    assert_eq!(active.point(1), Some(&point(1, 0, 2)));
    assert_ne!(active.point(1), Some(&point(1, 0, 3)));
    assert_eq!(state.primary_relation().hierarchy().active().point_count(), 2);
    assert_eq!(state.fingerprint(), &before_fingerprint);
}

#[test]
fn first_q_rotates_the_complete_active_axis() {
    let state = run(2);
    assert_eq!(state.xi().word().try_ascii_bytes().unwrap(), b"BQ");
    assert_eq!(state.xi().quarter_turns(), &nat(1));
    let active = state.primary_relation().hierarchy().active();
    assert_eq!(active.point(0), Some(&point(0, 0, 1)));
    assert_eq!(active.point(1), Some(&point(0, 1, 2)));
    assert_eq!(active.point(2), Some(&point(0, 1, 1)));
}

#[test]
fn first_l_and_post_l_updates_match_v19_v21() {
    let first_l = run(15);
    assert_eq!(first_l.xi().word().try_ascii_bytes().unwrap(), b"BQQBBBQBQBBQBBL");
    assert_eq!(first_l.xi().a(), &nat(1));
    assert_eq!(first_l.xi().u(), &nat(55));
    assert_eq!(first_l.xi().v(), &nat(89));
    assert_eq!(first_l.xi().quarter_turns(), &nat(5));
    assert_eq!(first_l.xi().k(), &nat(0));
    assert_eq!(first_l.xi().j(), &nat(7));

    let hierarchy = first_l.primary_relation().hierarchy();
    assert_eq!(hierarchy.completed_count(), 1);
    assert_eq!(hierarchy.layer(0).unwrap().point_count(), 11);
    assert_eq!(hierarchy.layer(0).unwrap().point(1), Some(&point(0, 1, 4895)));
    assert_eq!(hierarchy.layer(0).unwrap().point(9), Some(&point(0, 1, 2)));
    assert_eq!(hierarchy.layer(0).unwrap().point(10), Some(&point(0, 1, 1)));
    assert_eq!(hierarchy.active().point_count(), 2);
    assert_eq!(hierarchy.active().point(1), Some(&point(1, 0, 1)));

    let post_l_b = first_l.tick(&mut TickWorkspace::unbounded()).unwrap();
    assert_eq!(post_l_b.receipt().primitive(), Primitive::B);
    assert_eq!(
        post_l_b.state().primary_relation().hierarchy().layer(0),
        first_l.primary_relation().hierarchy().layer(0)
    );
    assert_eq!(
        post_l_b.state().primary_relation().hierarchy().active().point(1),
        Some(&point(55, 0, 144))
    );

    let post_l_q = post_l_b
        .state()
        .tick(&mut TickWorkspace::unbounded())
        .unwrap();
    assert_eq!(post_l_q.receipt().primitive(), Primitive::Q);
    assert_eq!(
        post_l_q.state().primary_relation().hierarchy().active().point(1),
        Some(&point(0, 55, 144))
    );
}

#[test]
fn second_l_preserves_the_ordered_completed_stack() {
    let state = run(45);
    let hierarchy = state.primary_relation().hierarchy();
    assert_eq!(state.xi().a(), &nat(2));
    assert_eq!(state.xi().quarter_turns(), &nat(16));
    assert_eq!(hierarchy.completed_count(), 2);
    assert_eq!(hierarchy.layer(0).unwrap().point_count(), 11);
    assert_eq!(hierarchy.layer(1).unwrap().point_count(), 20);
    assert_eq!(hierarchy.active().point_count(), 2);
}

#[test]
fn all_six_components_publish_one_committed_tick() {
    let state = run(17);
    assert_eq!(state.version(), &nat(17));
    assert_eq!(state.xi().word().len(), 17);
    assert_eq!(state.omega_plus().orientation(), ChartOrientation::Identity);
    assert_eq!(state.omega_minus().orientation(), ChartOrientation::Reversal);
    assert_eq!(
        state.transfer_plus_to_minus().direction(),
        TransferDirection::PlusToMinus
    );
    assert_eq!(
        state.transfer_minus_to_plus().direction(),
        TransferDirection::MinusToPlus
    );
    state.validate().unwrap();
}

#[test]
fn provisioning_failure_consumes_nothing_and_retry_self_emits_the_same_b() {
    let state = LiftedState::initial().unwrap();
    let before_word = state.xi().word().try_ascii_bytes().unwrap();
    let before_fingerprint = *state.fingerprint();
    let mut workspace = TickWorkspace::provisioned(0, 0, 0, 0);
    let error = state.tick(&mut workspace).unwrap_err();
    assert_eq!(
        error,
        CoreError::ProvisioningRequired(crate::ProvisioningDemand {
            resource: ProvisionedResource::PairLimbs,
            required: 1,
            provisioned: 0,
        })
    );
    assert_eq!(state.xi().word().try_ascii_bytes().unwrap(), before_word);
    assert_eq!(state.fingerprint(), &before_fingerprint);

    workspace.grow_pair_limbs(1);
    workspace.grow_word_bytes(1);
    workspace.grow_active_points(3);
    workspace.grow_completed_layers(0);
    let retry = state.tick(&mut workspace).unwrap();
    assert_eq!(retry.receipt().primitive(), Primitive::B);
    assert_eq!(retry.state().xi().word().try_ascii_bytes().unwrap(), b"B");
}

#[test]
fn failure_after_every_candidate_stage_publishes_nothing() {
    let state = LiftedState::initial().unwrap();
    let fingerprint = *state.fingerprint();
    let word = state.xi().word().try_ascii_bytes().unwrap();
    let stages = [
        CandidateStage::Xi,
        CandidateStage::PrimaryRelation,
        CandidateStage::OmegaPlus,
        CandidateStage::OmegaMinus,
        CandidateStage::PlusToMinus,
        CandidateStage::MinusToPlus,
        CandidateStage::Validation,
        CandidateStage::Fingerprint,
    ];
    for stage in stages {
        let error = state
            .tick(&mut TickWorkspace::fail_after(stage))
            .unwrap_err();
        assert_eq!(error, CoreError::Allocation);
        assert_eq!(state.fingerprint(), &fingerprint);
        assert_eq!(state.xi().word().try_ascii_bytes().unwrap(), word);
        assert_eq!(state.version(), &BigNat::zero());
    }
}

#[test]
fn runner_batching_changes_no_executed_prefix() {
    let whole = run(45);
    let first = run_ticks(
        LiftedState::initial().unwrap(),
        15,
        &mut TickWorkspace::unbounded(),
    )
    .unwrap()
    .into_parts()
    .0;
    let split = run_ticks(first, 30, &mut TickWorkspace::unbounded())
        .unwrap()
        .into_parts()
        .0;
    assert_eq!(whole, split);
}

#[test]
fn exact_custody_matches_the_accepted_10000_tick_oracle() {
    let mut state = PrimitiveState::initial().unwrap();
    let mut counts = [0_usize; 3];
    for _ in 0..10_000 {
        let (next, primitive, _) = state.self_emitted_tick().unwrap();
        counts[usize::from(primitive.code() - 1)] += 1;
        state = next;
    }

    assert_eq!(counts, [5903, 4088, 9]);
    assert_eq!(state.a(), &nat(9));
    assert_eq!(state.k(), &nat(1031));
    assert_eq!(state.j(), &nat(4098));
    assert_eq!(state.quarter_turns(), &nat(4088));
    assert_eq!(state.word().len(), 10_000);

    let word = state.word().try_ascii_bytes().unwrap();
    assert_eq!(
        &word[..64],
        b"BQQBBBQBQBBQBBLBQBQBBQBQBBQBQBQBBQBQBBQBQBBBLQBQBBQBQBBQBQBBQBQB"
    );
    assert_eq!(
        sha256(&word),
        hex_digest("4c2b050028237179f126f2e03504e7a3384daa7d9343bd81a80732a504cd132e")
    );
    assert_eq!(
        sha256(&state.u().try_to_be_bytes().unwrap()),
        hex_digest("692dbeae709515d6a8252c19c4e281109f0377627439488926d672a7c1dde263")
    );
    assert_eq!(
        sha256(&state.v().try_to_be_bytes().unwrap()),
        hex_digest("807e1fe0ef76cf0124b3ffe56dcb55a8706b21ef657f4fb3f0aeaed848ed2157")
    );
}

fn hex_digest(text: &str) -> [u8; 32] {
    let bytes = text.as_bytes();
    assert_eq!(bytes.len(), 64);
    let mut output = [0_u8; 32];
    for index in 0..32 {
        output[index] = (nibble(bytes[index * 2]) << 4) | nibble(bytes[index * 2 + 1]);
    }
    output
}

fn nibble(value: u8) -> u8 {
    match value {
        b'0'..=b'9' => value - b'0',
        b'a'..=b'f' => value - b'a' + 10,
        _ => panic!("invalid hex"),
    }
}

#[test]
fn exact_word_storage_has_no_zero_codes_in_the_live_prefix() {
    let state = run(103);
    let mut decoded = Vec::new();
    decoded.try_reserve_exact(state.xi().word().len()).unwrap();
    for index in 0..state.xi().word().len() {
        decoded.push(state.xi().word().primitive(index).unwrap().ascii());
    }
    assert_eq!(decoded, state.xi().word().try_ascii_bytes().unwrap());
}

#[test]
fn exact_point_and_relation_queries_exhaust_finite_checkpoints() {
    for tick in [0, 1, 2, 15, 16, 17, 45] {
        let state = run(tick);
        let hierarchy = state.primary_relation().hierarchy();
        let summary = state.layer_summary().unwrap();
        assert_binding(&summary, &state);
        assert_eq!(summary.normalized_query(), &ExactQuery::LayerSummary);
        assert_eq!(summary.value().completed_count(), hierarchy.completed_count());
        assert_eq!(
            summary.value().active_layer(),
            LayerRef::new(hierarchy.completed_count())
        );

        let layer_count = hierarchy.completed_count() + 1;
        for layer_ordinal in 0..layer_count {
            let layer_ref = LayerRef::new(layer_ordinal);
            let layer = hierarchy.layer(layer_ordinal).unwrap();
            let count = state.point_count(layer_ref).unwrap();
            assert_binding(&count, &state);
            assert_eq!(count.value(), &layer.point_count());

            for point_ordinal in 0..layer.point_count() {
                let reference = PointRef::new(layer_ordinal, point_ordinal);
                let observed = state.primary_point(reference).unwrap();
                assert_binding(&observed, &state);
                assert_eq!(observed.value(), layer.point(point_ordinal).unwrap());

                for right_ordinal in 0..layer.point_count() {
                    let right = PointRef::new(layer_ordinal, right_ordinal);
                    let membership = state
                        .same_layer_membership(reference, right)
                        .unwrap();
                    assert_binding(&membership, &state);
                    assert_eq!(membership.value(), &(point_ordinal < right_ordinal));
                }
            }
        }

        for left_layer in 0..layer_count {
            for right_layer in 0..layer_count {
                if left_layer == right_layer {
                    continue;
                }
                let left_count = hierarchy.layer(left_layer).unwrap().point_count();
                let right_count = hierarchy.layer(right_layer).unwrap().point_count();
                for left_point in 0..left_count {
                    for right_point in 0..right_count {
                        let membership = state
                            .cross_layer_membership(
                                PointRef::new(left_layer, left_point),
                                PointRef::new(right_layer, right_point),
                            )
                            .unwrap();
                        assert_binding(&membership, &state);
                        assert!(*membership.value());
                    }
                }
            }
        }
    }
}

#[test]
fn chart_and_transfer_queries_are_exact_typed_inverses() {
    for tick in [0, 1, 2, 15, 16, 17, 45] {
        let state = run(tick);
        let hierarchy = state.primary_relation().hierarchy();
        for layer_ordinal in 0..=hierarchy.completed_count() {
            let layer = hierarchy.layer(layer_ordinal).unwrap();
            for point_ordinal in 0..layer.point_count() {
                let base = PointRef::new(layer_ordinal, point_ordinal);
                let plus = state.plus_chart_image(base).unwrap();
                let minus = state.minus_chart_image(base).unwrap();
                let plus_to_minus = state
                    .plus_to_minus_image(PlusPointRef::new(base))
                    .unwrap();
                let minus_to_plus = state
                    .minus_to_plus_image(MinusPointRef::new(base))
                    .unwrap();

                assert_binding(&plus, &state);
                assert_binding(&minus, &state);
                assert_binding(&plus_to_minus, &state);
                assert_binding(&minus_to_plus, &state);
                assert_eq!(plus.value().base(), base);
                assert_eq!(minus.value().base(), base);
                assert_eq!(plus.value().value(), layer.point(point_ordinal).unwrap());
                assert_eq!(
                    minus.value().value(),
                    layer.point(layer.point_count() - 1 - point_ordinal).unwrap()
                );
                assert_eq!(plus_to_minus.value(), minus.value());
                assert_eq!(minus_to_plus.value(), plus.value());
            }
        }
    }
}

#[test]
fn relation_images_map_every_endpoint_factorwise() {
    let state = run(45);
    let hierarchy = state.primary_relation().hierarchy();
    let layer_count = hierarchy.completed_count() + 1;

    for left_layer in 0..layer_count {
        for right_layer in 0..layer_count {
            let left_count = hierarchy.layer(left_layer).unwrap().point_count();
            let right_count = hierarchy.layer(right_layer).unwrap().point_count();
            for left_point in 0..left_count {
                for right_point in 0..right_count {
                    if left_layer == right_layer && left_point >= right_point {
                        continue;
                    }
                    let left = PointRef::new(left_layer, left_point);
                    let right = PointRef::new(right_layer, right_point);
                    let plus_left = state.plus_chart_image(left).unwrap();
                    let plus_right = state.plus_chart_image(right).unwrap();
                    let minus_left = state.minus_chart_image(left).unwrap();
                    let minus_right = state.minus_chart_image(right).unwrap();

                    let plus_pair = state.plus_chart_relation_image(left, right).unwrap();
                    let minus_pair = state.minus_chart_relation_image(left, right).unwrap();
                    let forward_pair = state
                        .plus_to_minus_relation_image(
                            PlusPointRef::new(left),
                            PlusPointRef::new(right),
                        )
                        .unwrap();
                    let reverse_pair = state
                        .minus_to_plus_relation_image(
                            MinusPointRef::new(left),
                            MinusPointRef::new(right),
                        )
                        .unwrap();

                    assert_eq!(plus_pair.value().left(), plus_left.value());
                    assert_eq!(plus_pair.value().right(), plus_right.value());
                    assert_eq!(minus_pair.value().left(), minus_left.value());
                    assert_eq!(minus_pair.value().right(), minus_right.value());
                    assert_eq!(forward_pair.value(), minus_pair.value());
                    assert_eq!(reverse_pair.value(), plus_pair.value());
                }
            }
        }
    }
}

#[test]
fn query_errors_never_collapse_into_false_membership() {
    let initial = LiftedState::initial().unwrap();
    let bad_layer = LayerRef::new(1);
    assert_eq!(
        initial.point_count(bad_layer).unwrap_err(),
        QueryError::LayerOutOfRange {
            requested: bad_layer,
            layer_count: 1,
        }
    );

    let bad_point = PointRef::new(0, 2);
    assert_eq!(
        initial.primary_point(bad_point).unwrap_err(),
        QueryError::PointOutOfRange {
            requested: bad_point,
            point_count: 2,
        }
    );

    let first_l = run(15);
    let completed_zero = PointRef::new(0, 0);
    let active_zero = PointRef::new(1, 0);
    assert_eq!(
        first_l
            .same_layer_membership(completed_zero, active_zero)
            .unwrap_err(),
        QueryError::ExpectedSameLayer {
            left: completed_zero,
            right: active_zero,
        }
    );
    assert_eq!(
        first_l
            .cross_layer_membership(completed_zero, PointRef::new(0, 1))
            .unwrap_err(),
        QueryError::ExpectedDistinctLayers {
            left: completed_zero,
            right: PointRef::new(0, 1),
        }
    );
    assert!(
        !first_l
            .same_layer_membership(PointRef::new(0, 1), completed_zero)
            .unwrap()
            .into_value()
    );
    assert_eq!(
        first_l
            .plus_chart_relation_image(PointRef::new(0, 1), completed_zero)
            .unwrap_err(),
        QueryError::PairNotInPrimaryRelation {
            left: PointRef::new(0, 1),
            right: completed_zero,
        }
    );
}

#[test]
fn repeated_coordinates_retain_distinct_layer_identity() {
    let state = run(15);
    let completed_zero = PointRef::new(0, 0);
    let active_zero = PointRef::new(1, 0);
    let completed = state.primary_point(completed_zero).unwrap();
    let active = state.primary_point(active_zero).unwrap();
    assert_eq!(completed.value(), active.value());
    assert_ne!(completed_zero, active_zero);
    assert!(
        state
            .cross_layer_membership(completed_zero, active_zero)
            .unwrap()
            .into_value()
    );
    assert_ne!(
        state.plus_chart_image(completed_zero).unwrap().value().base(),
        state.plus_chart_image(active_zero).unwrap().value().base()
    );
}

#[test]
fn queries_are_order_independent_and_publish_no_state() {
    let state = run(17);
    let before_bytes = state.canonical_bytes().unwrap();
    let before_fingerprint = *state.fingerprint();
    let before_word = state.xi().word().try_ascii_bytes().unwrap();
    let base = PointRef::new(1, 1);

    let first_minus = state.minus_chart_image(base).unwrap();
    let plus = state.plus_chart_image(base).unwrap();
    let relation = state
        .same_layer_membership(PointRef::new(1, 0), base)
        .unwrap();
    let transfer = state
        .plus_to_minus_image(PlusPointRef::new(base))
        .unwrap();
    let second_minus = state.minus_chart_image(base).unwrap();

    assert_eq!(first_minus, second_minus);
    assert_eq!(transfer.value(), first_minus.value());
    assert_eq!(plus.normalized_query(), &ExactQuery::PlusChartImage { base });
    assert!(*relation.value());
    assert_eq!(state.canonical_bytes().unwrap(), before_bytes);
    assert_eq!(state.fingerprint(), &before_fingerprint);
    assert_eq!(state.xi().word().try_ascii_bytes().unwrap(), before_word);
    assert_eq!(state.version(), &nat(17));
}

#[test]
fn completed_layers_remain_exact_across_active_b_and_q() {
    let first_l = run(15);
    let post_l_q = run(17);
    let completed_count = first_l
        .point_count(LayerRef::new(0))
        .unwrap()
        .into_value();
    assert_eq!(
        post_l_q
            .point_count(LayerRef::new(0))
            .unwrap()
            .into_value(),
        completed_count
    );
    for point_ordinal in 0..completed_count {
        let reference = PointRef::new(0, point_ordinal);
        assert_eq!(
            first_l.primary_point(reference).unwrap().value(),
            post_l_q.primary_point(reference).unwrap().value()
        );
    }
}

#[test]
fn stale_observations_and_corrupted_points_are_rejected() {
    let initial = LiftedState::initial().unwrap();
    let observation = initial.primary_point(PointRef::new(0, 1)).unwrap();
    let next = run(1);
    assert_eq!(
        observation.validate_binding(&next).unwrap_err(),
        QueryError::ObservationVersionMismatch
    );

    let mut corrupted = run(1);
    corrupted.replace_active_point_for_test(1, point(0, 1, 2));
    assert_eq!(
        corrupted
            .primary_point(PointRef::new(0, 1))
            .unwrap_err(),
        QueryError::Core(CoreError::InvalidState(
            "full-state fingerprint mismatch"
        ))
    );
}

#[test]
fn negative_view_substitutes_are_observably_wrong() {
    let initial = LiftedState::initial().unwrap();
    let first_b = run(1);
    let base = PointRef::new(0, 1);
    let plus = first_b.plus_chart_image(PointRef::new(0, 0)).unwrap();
    let minus = first_b.minus_chart_image(PointRef::new(0, 0)).unwrap();
    let stale_minus = initial.minus_chart_image(base).unwrap();
    let live_minus = first_b.minus_chart_image(base).unwrap();

    assert_ne!(plus.value().value(), minus.value().value());
    assert_ne!(stale_minus.value().value(), live_minus.value().value());
    assert_eq!(
        first_b
            .plus_to_minus_image(PlusPointRef::new(base))
            .unwrap()
            .value(),
        live_minus.value()
    );
}
