use cortex_port::{
    CortexReadPort, LayerRef as ReadLayerRef, MinusPointRef as ReadMinusPointRef,
    PlusPointRef as ReadPlusPointRef, PointRef as ReadPointRef, PortError, ReadBinding, ReadError,
    ReadQuery, READ_CONTRACT_VERSION,
};
use orthad_arithmetic::BigNat;

use crate::{run_ticks, LiftedState, TickWorkspace};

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

#[test]
fn cortex_port_exposes_every_exact_oi2_query_at_one_binding() {
    let state = run(45);
    let port = CortexReadPort::bind(&state).unwrap();
    let left = ReadPointRef::new(0, 0);
    let right = ReadPointRef::new(0, 1);
    let cross = ReadPointRef::new(1, 0);
    let plus_left = ReadPlusPointRef::new(left);
    let plus_right = ReadPlusPointRef::new(right);
    let minus_left = ReadMinusPointRef::new(left);
    let minus_right = ReadMinusPointRef::new(right);
    let queries = [
        ReadQuery::LayerSummary,
        ReadQuery::PointCount {
            layer: ReadLayerRef::new(0),
        },
        ReadQuery::PrimaryPoint { point: left },
        ReadQuery::SameLayerMembership { left, right },
        ReadQuery::CrossLayerMembership { left, right: cross },
        ReadQuery::PlusChartImage { base: left },
        ReadQuery::MinusChartImage { base: left },
        ReadQuery::PlusToMinusImage { source: plus_left },
        ReadQuery::MinusToPlusImage { source: minus_left },
        ReadQuery::PlusChartRelationImage { left, right },
        ReadQuery::MinusChartRelationImage { left, right },
        ReadQuery::PlusToMinusRelationImage {
            left: plus_left,
            right: plus_right,
        },
        ReadQuery::MinusToPlusRelationImage {
            left: minus_left,
            right: minus_right,
        },
    ];

    for query in queries {
        let observation = port.observe(query).unwrap();
        assert_eq!(observation.contract_version(), READ_CONTRACT_VERSION);
        assert_eq!(observation.binding(), port.binding());
        assert_eq!(observation.query(), query);
        assert!(observation.is_well_typed());
    }
    assert_eq!(port.binding().state_version(), state.version());
    assert_eq!(port.binding().state_fingerprint(), state.fingerprint());
}

#[test]
fn cortex_queries_publish_no_state_and_execute_no_tick() {
    let state = run(45);
    let before_bytes = state.canonical_bytes().unwrap();
    let before_fingerprint = *state.fingerprint();
    let before_word = state.xi().word().try_ascii_bytes().unwrap();
    let port = CortexReadPort::bind(&state).unwrap();
    let point = ReadPointRef::new(0, 0);

    for query in [
        ReadQuery::MinusChartImage { base: point },
        ReadQuery::LayerSummary,
        ReadQuery::PrimaryPoint { point },
        ReadQuery::LayerSummary,
        ReadQuery::PlusChartImage { base: point },
    ] {
        port.observe(query).unwrap();
    }

    assert_eq!(state.canonical_bytes().unwrap(), before_bytes);
    assert_eq!(state.fingerprint(), &before_fingerprint);
    assert_eq!(state.xi().word().try_ascii_bytes().unwrap(), before_word);
}

#[test]
fn cortex_bind_at_rejects_stale_version_and_fingerprint() {
    let old_state = run(45);
    let old_port = CortexReadPort::bind(&old_state).unwrap();
    let new_state = run(46);
    assert!(matches!(
        CortexReadPort::bind_at(&new_state, old_port.binding()),
        Err(PortError::StaleVersion)
    ));

    let wrong_fingerprint = ReadBinding::new(new_state.version().try_clone().unwrap(), [0xa5; 32]);
    assert!(matches!(
        CortexReadPort::bind_at(&new_state, &wrong_fingerprint),
        Err(PortError::StaleFingerprint)
    ));
}

#[test]
fn query_cadence_cannot_change_an_explicitly_advanced_prefix() {
    let mut observed = LiftedState::initial().unwrap();
    let mut workspace = TickWorkspace::unbounded();
    for _ in 0..103 {
        let port = CortexReadPort::bind(&observed).unwrap();
        port.observe(ReadQuery::LayerSummary).unwrap();
        port.observe(ReadQuery::PrimaryPoint {
            point: ReadPointRef::new(0, 0),
        })
        .unwrap();
        observed = observed.tick(&mut workspace).unwrap().into_parts().0;
    }

    let uninterrupted = run(103);
    assert_eq!(observed.version(), uninterrupted.version());
    assert_eq!(observed.fingerprint(), uninterrupted.fingerprint());
    assert_eq!(
        observed.xi().word().try_ascii_bytes().unwrap(),
        uninterrupted.xi().word().try_ascii_bytes().unwrap()
    );
}

#[test]
fn cortex_port_dependency_graph_has_no_execution_or_persistence_crate() {
    let manifest = include_str!("../../cortex-port/Cargo.toml");
    assert!(manifest.contains("orthad-read-contract"));
    assert!(!manifest.contains("orthad-core"));
    assert!(!manifest.contains("orthad-arithmetic"));

    let invalid = ReadQuery::PointCount {
        layer: ReadLayerRef::new(u64::MAX),
    };
    let state = LiftedState::initial().unwrap();
    let port = CortexReadPort::bind(&state).unwrap();
    assert!(matches!(
        port.observe(invalid),
        Err(PortError::Read(
            ReadError::LayerOutOfRange { .. } | ReadError::IndexTooWide
        ))
    ));
    assert_eq!(state.version(), &BigNat::zero());
}
