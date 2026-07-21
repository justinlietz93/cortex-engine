use qbl_abi::{
    QblAdmissionReason, QblCustodyStateU64, QblInspectStateU64,
    QblInspectionU64, QblOrthadAxisU128, QblOrthadLocalStateU64, QblPairU64,
    QblPrimitive, QblRetainedStateU64, QblStatus,
    QblTransitionU64, QBL_ABI_VERSION_V0,
};
use qbl_persistence::{load, save_atomic, OwnedOrthadState};
use std::env;
use std::path::PathBuf;
use std::process::ExitCode;

fn usage() {
    eprintln!("usage:");
    eprintln!("  qbl-cli abi");
    eprintln!("  qbl-cli b <u> <v>");
    eprintln!("  qbl-cli corridor <steps>");
    eprintln!("  qbl-cli inspect <domain> <k> <quarter_turns> <u> <v>");
    eprintln!("  qbl-cli step <domain> <k> <quarter_turns> <u> <v>");
    eprintln!("  qbl-cli trace <transitions>");
    eprintln!("  qbl-cli record-trace <transitions>");
    eprintln!("  qbl-cli orthad-trace <transitions>");
    eprintln!("  qbl-cli snapshot-save <transitions> <path>");
    eprintln!("  qbl-cli snapshot-inspect <path>");
    eprintln!("  qbl-cli snapshot-resume <path> <more-transitions>");
    eprintln!("  qbl-cli first-domain-inspect");
    eprintln!("  qbl-cli self-test");
}

fn status_name(status: QblStatus) -> &'static str {
    match status {
        QblStatus::OK => "OK",
        QblStatus::NULL => "NULL",
        QblStatus::INVALID_PAIR => "INVALID_PAIR",
        QblStatus::OVERFLOW => "OVERFLOW",
        QblStatus::INVALID_STATE => "INVALID_STATE",
        QblStatus::DOMAIN_RANGE => "DOMAIN_RANGE",
        QblStatus::NEEDS_WIDE_PAIR => "NEEDS_WIDE_PAIR",
        QblStatus::WORD_FULL => "WORD_FULL",
        QblStatus::INVALID_WORD => "INVALID_WORD",
        QblStatus::ORTHAD_FULL => "ORTHAD_FULL",
        QblStatus::INVALID_ORTHAD => "INVALID_ORTHAD",
        QblStatus::SNAPSHOT_BUFFER_SMALL => "SNAPSHOT_BUFFER_SMALL",
        QblStatus::INVALID_SNAPSHOT => "INVALID_SNAPSHOT",
        QblStatus::SNAPSHOT_CHECKSUM => "SNAPSHOT_CHECKSUM",
        QblStatus::SNAPSHOT_AXIS_CAPACITY => "SNAPSHOT_AXIS_CAPACITY",
        QblStatus::SNAPSHOT_VERSION => "SNAPSHOT_VERSION",
        _ => "UNKNOWN",
    }
}

fn primitive_name(primitive: u32) -> &'static str {
    match QblPrimitive(primitive) {
        QblPrimitive::B => "B",
        QblPrimitive::Q => "Q",
        QblPrimitive::L => "L",
        _ => "NONE",
    }
}

fn primitive_letter(primitive: u32) -> Result<char, String> {
    match QblPrimitive(primitive) {
        QblPrimitive::B => Ok('B'),
        QblPrimitive::Q => Ok('Q'),
        QblPrimitive::L => Ok('L'),
        _ => Err(format!("unexpected primitive {primitive}")),
    }
}

fn reason_name(reason: u32) -> &'static str {
    match QblAdmissionReason(reason) {
        QblAdmissionReason::B_NEXT_WITHIN_CAPACITY => "B_NEXT_WITHIN_CAPACITY",
        QblAdmissionReason::B_FINAL_CROSSING => "B_FINAL_CROSSING",
        QblAdmissionReason::Q_B_BLOCKED_POSITION_AVAILABLE => {
            "Q_B_BLOCKED_POSITION_AVAILABLE"
        }
        QblAdmissionReason::L_DOMAIN_SATURATED => "L_DOMAIN_SATURATED",
        _ => "NONE",
    }
}

fn parse_u64(text: Option<String>, name: &str) -> Result<u64, String> {
    let text = text.ok_or_else(|| format!("missing {name}"))?;
    text.parse::<u64>()
        .map_err(|error| format!("invalid {name}: {error}"))
}

fn parse_state(mut args: impl Iterator<Item = String>) -> Result<QblCustodyStateU64, String> {
    let domain = parse_u64(args.next(), "domain")?;
    let local_position = parse_u64(args.next(), "k")?;
    let quarter_turns = parse_u64(args.next(), "quarter_turns")?;
    let u = parse_u64(args.next(), "u")?;
    let v = parse_u64(args.next(), "v")?;
    Ok(QblCustodyStateU64::new(
        domain,
        local_position,
        quarter_turns,
        u,
        v,
    ))
}

fn inspect_text(state: &QblInspectStateU64) -> Result<(), String> {
    let mut inspection = QblInspectionU64::default();
    let status = qbl_kernel::inspect(state, &mut inspection);
    println!("status={} code={}", status_name(status), status.0);
    if !status.is_ok() {
        return Err("inspection rejected".to_owned());
    }
    println!(
        "next={} reason={}",
        primitive_name(inspection.primitive),
        reason_name(inspection.reason)
    );
    println!(
        "A={} k={} quarter_turns={} q=({},{})",
        state.domain, state.local_position, state.quarter_turns, state.u, state.v
    );
    println!(
        "N={} j={} capacity=2^{}",
        inspection.phase_positions,
        inspection.global_position,
        inspection.capacity_exponent
    );
    println!(
        "can_b={} can_q={} terminal={}",
        inspection.can_b, inspection.can_q, inspection.terminal_position
    );
    Ok(())
}

fn step_text(state: &mut QblCustodyStateU64) -> Result<(), String> {
    let before = *state;
    let mut receipt = QblTransitionU64::default();
    let status = qbl_kernel::step(state, &mut receipt);
    println!("status={} code={}", status_name(status), status.0);
    if !status.is_ok() {
        return Err("step rejected".to_owned());
    }
    println!(
        "primitive={} reason={} changed={}",
        primitive_name(receipt.primitive),
        reason_name(receipt.reason),
        receipt.state_changed
    );
    println!("before={before:?}");
    println!("after={state:?}");
    println!(
        "before: N={} j={} capacity=2^{}",
        receipt.before_phase_positions,
        receipt.before_global_position,
        receipt.before_capacity_exponent
    );
    println!(
        "after: N={} j={} capacity=2^{}",
        receipt.after_phase_positions,
        receipt.after_global_position,
        receipt.after_capacity_exponent
    );
    Ok(())
}

fn run_trace(transitions: u64) -> Result<(), String> {
    if transitions > 4096 {
        return Err("CP3 trace is limited to 4096 transitions".to_owned());
    }
    let mut state = QblCustodyStateU64::new(0, 0, 0, 1, 1);
    let mut word = String::with_capacity(transitions as usize);
    for index in 0..transitions {
        let mut receipt = QblTransitionU64::default();
        let status = qbl_kernel::step(&mut state, &mut receipt);
        if !status.is_ok() {
            return Err(format!(
                "transition {} failed: {}",
                index + 1,
                status_name(status)
            ));
        }
        let letter = primitive_letter(receipt.primitive)?;
        word.push(letter);
        println!(
            "transition={} primitive={} A={} k={} quarter_turns={} q=({},{}) j={}",
            index + 1,
            letter,
            state.domain,
            state.local_position,
            state.quarter_turns,
            state.u,
            state.v,
            receipt.after_global_position
        );
    }
    println!("word={word}");
    println!("final={state:?}");
    Ok(())
}


fn run_record_trace(transitions: u64) -> Result<(), String> {
    if transitions > 4096 {
        return Err("CP4 record trace is limited to 4096 transitions".to_owned());
    }
    let byte_count = ((transitions + 3) >> 2) as usize;
    let mut bytes = vec![0_u8; byte_count.max(1)];
    let mut state = QblRetainedStateU64::new(
        0, 0, 0, 1, 1, bytes.as_mut_ptr(), transitions, 0,
    );
    let mut word = String::with_capacity(transitions as usize);
    for index in 0..transitions {
        let mut receipt = QblTransitionU64::default();
        let status = qbl_kernel::step_record(&mut state, &mut receipt);
        if !status.is_ok() {
            return Err(format!(
                "record transition {} failed: {}",
                index + 1,
                status_name(status)
            ));
        }
        word.push(primitive_letter(receipt.primitive)?);
    }
    let packed_hex = bytes[..byte_count]
        .iter()
        .map(|byte| format!("{byte:02x}"))
        .collect::<String>();
    println!("word_length={}", state.word_length);
    println!("word={word}");
    println!("packed_hex={packed_hex}");
    println!(
        "final A={} k={} quarter_turns={} q=({},{})",
        state.domain, state.local_position, state.quarter_turns, state.u, state.v
    );
    Ok(())
}

fn run_orthad_trace(transitions: u64) -> Result<(), String> {
    if transitions > 4096 {
        return Err("CP5 orthad trace is limited to 4096 transitions".to_owned());
    }
    let mut axes = vec![QblOrthadAxisU128::default(); 64];
    axes[0] = QblOrthadAxisU128::identity(1, 0);
    let mut state = QblOrthadLocalStateU64::new(
        0, 0, 0, 1, 1, axes.as_mut_ptr(), axes.len() as u64, 1,
    );
    let mut observed = String::with_capacity(transitions as usize);
    for index in 0..transitions {
        let mut receipt = QblTransitionU64::default();
        let status = qbl_kernel::step_orthad_local(&mut state, &mut receipt);
        if !status.is_ok() {
            return Err(format!(
                "orthad transition {} failed: {}",
                index + 1, status_name(status)
            ));
        }
        observed.push(primitive_letter(receipt.primitive)?);
        receipt = QblTransitionU64::default();
        let _ = receipt;
    }
    println!("observed_prefix={observed}");
    println!(
        "final A={} k={} quarter_turns={} q=({},{}) axis_count={}",
        state.domain, state.local_position, state.quarter_turns,
        state.u, state.v, state.axis_count
    );
    for (index, axis) in axes[..state.axis_count as usize].iter().enumerate() {
        let kind = if axis.flags == qbl_abi::QBL_ORTHAD_AXIS_ACTIVE {
            "active"
        } else if axis.flags == qbl_abi::QBL_ORTHAD_AXIS_LATCHED {
            "latched"
        } else {
            "invalid"
        };
        println!(
            "axis={} kind={} phase={} origin={:016x}{:016x} current={:016x}{:016x}",
            index, kind, axis.phase_quadrant,
            axis.origin_product_hi, axis.origin_product_lo,
            axis.current_product_hi, axis.current_product_lo
        );
    }
    Ok(())
}

fn step_owned(state: &mut OwnedOrthadState) -> Result<(), String> {
    loop {
        let mut receipt = QblTransitionU64::default();
        let status = state.with_ffi_mut(|ffi| {
            qbl_kernel::step_orthad_local(ffi, &mut receipt)
        });
        if status == QblStatus::ORTHAD_FULL {
            state
                .ensure_axis_capacity(state.axis_capacity() + 1)
                .map_err(|error| error.to_string())?;
            continue;
        }
        if !status.is_ok() {
            return Err(format!("wordless Orthad step failed: {}", status_name(status)));
        }
        return Ok(());
    }
}

fn print_owned_state(state: &OwnedOrthadState) {
    println!(
        "A={} k={} quarter_turns={} q=({},{}) axis_count={}",
        state.domain,
        state.local_position,
        state.quarter_turns,
        state.u,
        state.v,
        state.axis_count()
    );
    for (index, axis) in state.axes().iter().enumerate() {
        let kind = if axis.flags == qbl_abi::QBL_ORTHAD_AXIS_ACTIVE {
            "active"
        } else {
            "latched"
        };
        println!(
            "axis={} kind={} phase={} origin={:016x}{:016x} current={:016x}{:016x}",
            index,
            kind,
            axis.phase_quadrant,
            axis.origin_product_hi,
            axis.origin_product_lo,
            axis.current_product_hi,
            axis.current_product_lo
        );
    }
}

fn run_snapshot_save(transitions: u64, path: PathBuf) -> Result<(), String> {
    if transitions > 4096 {
        return Err("CP6 fixed-width snapshot run is limited to 4096 transitions".to_owned());
    }
    let mut state = OwnedOrthadState::identity();
    state.ensure_axis_capacity(8).map_err(|error| error.to_string())?;
    for _ in 0..transitions {
        step_owned(&mut state)?;
    }
    save_atomic(&path, &state).map_err(|error| error.to_string())?;
    let bytes = std::fs::metadata(&path)
        .map_err(|error| error.to_string())?
        .len();
    println!("snapshot_path={}", path.display());
    println!("snapshot_bytes={bytes}");
    println!("stored_word_bytes=0");
    print_owned_state(&state);
    Ok(())
}

fn run_snapshot_inspect(path: PathBuf) -> Result<(), String> {
    let state = load(&path).map_err(|error| error.to_string())?;
    println!("snapshot_path={}", path.display());
    println!("stored_word_bytes=0");
    print_owned_state(&state);
    Ok(())
}

fn run_snapshot_resume(path: PathBuf, transitions: u64) -> Result<(), String> {
    if transitions > 4096 {
        return Err("CP6 fixed-width resume is limited to 4096 transitions".to_owned());
    }
    let mut state = load(&path).map_err(|error| error.to_string())?;
    state
        .ensure_axis_capacity((state.axis_count() + 8).min(60))
        .map_err(|error| error.to_string())?;
    for _ in 0..transitions {
        step_owned(&mut state)?;
    }
    println!("resumed_from={}", path.display());
    println!("additional_transitions={transitions}");
    println!("stored_word_bytes=0");
    print_owned_state(&state);
    Ok(())
}

fn run_self_test() -> Result<(), String> {
    let probe = qbl_kernel::abi_probe();
    if probe.version != QBL_ABI_VERSION_V0 {
        return Err(format!("ABI version mismatch: {probe:?}"));
    }

    let mut checked = 0_u64;
    for domain in 0..=4_u64 {
        let phase_positions = 6_u64 << domain;
        for local_position in 0..phase_positions {
            for u in 1..=64_u64 {
                for v in u..=64_u64 {
                    let input = QblCustodyStateU64::new(
                        domain,
                        local_position,
                        local_position + domain + u + v,
                        u,
                        v,
                    );
                    let mut assembly_state = input;
                    let mut reference_state = input;
                    let mut assembly_receipt = QblTransitionU64::default();
                    let mut reference_receipt = QblTransitionU64::default();
                    let assembly_status =
                        qbl_kernel::step(&mut assembly_state, &mut assembly_receipt);
                    let reference_status = qbl_reference::step(
                        &mut reference_state,
                        &mut reference_receipt,
                    );
                    if assembly_status != reference_status
                        || assembly_state != reference_state
                        || assembly_receipt != reference_receipt
                    {
                        return Err(format!(
                            "CP3 mismatch at {input:?}: assembly={assembly_state:?} \
                             {assembly_receipt:?} {assembly_status:?}; \
                             reference={reference_state:?} {reference_receipt:?} \
                             {reference_status:?}"
                        ));
                    }
                    checked += 1;
                }
            }
        }
    }

    let mut state = QblCustodyStateU64::new(0, 0, 0, 1, 1);
    let mut word = String::new();
    for _ in 0..64 {
        let mut receipt = QblTransitionU64::default();
        let status = qbl_kernel::step(&mut state, &mut receipt);
        if !status.is_ok() {
            return Err(format!("64-prefix failed: {status:?}"));
        }
        word.push(primitive_letter(receipt.primitive)?);
    }
    if word.as_bytes()[63] != b'B' {
        return Err(format!("transition 64 was not B: {word}"));
    }

    println!(
        "PASS: ABI, {checked} CP3 differential states, and no fixed transition-64 event"
    );
    Ok(())
}

fn first_domain_inspect() -> Result<(), String> {
    let mut state = QblCustodyStateU64::new(0, 0, 0, 1, 1);
    let mut word = String::new();
    for index in 0..16 {
        let mut inspection = QblInspectionU64::default();
        let status = qbl_kernel::inspect(&state, &mut inspection);
        if !status.is_ok() {
            return Err(format!("inspection {index} failed: {status:?}"));
        }
        let letter = primitive_letter(inspection.primitive)?;
        word.push(letter);
        println!(
            "index={index} A={} k={} q=({},{}) j={} capacity=2^{} next={} reason={}",
            state.domain,
            state.local_position,
            state.u,
            state.v,
            inspection.global_position,
            inspection.capacity_exponent,
            letter,
            reason_name(inspection.reason)
        );
        let mut receipt = QblTransitionU64::default();
        let step_status = qbl_kernel::step(&mut state, &mut receipt);
        if !step_status.is_ok() {
            return Err(format!("step {index} failed: {step_status:?}"));
        }
    }
    println!("word={word}");
    Ok(())
}

fn main() -> ExitCode {
    let mut args = env::args();
    let _program = args.next();
    let Some(command) = args.next() else {
        usage();
        return ExitCode::from(2);
    };

    let result = match command.as_str() {
        "abi" => {
            println!("{:#?}", qbl_kernel::abi_probe());
            Ok(())
        }
        "b" => match (parse_u64(args.next(), "u"), parse_u64(args.next(), "v")) {
            (Ok(u), Ok(v)) => {
                let mut pair = QblPairU64::new(u, v);
                let status = qbl_kernel::refine(&mut pair);
                println!(
                    "status={} code={} u={} v={}",
                    status_name(status),
                    status.0,
                    pair.u,
                    pair.v
                );
                status
                    .is_ok()
                    .then_some(())
                    .ok_or_else(|| "refinement rejected".to_owned())
            }
            (Err(error), _) | (_, Err(error)) => Err(error),
        },
        "corridor" => match parse_u64(args.next(), "steps") {
            Ok(steps) => {
                let mut pair = QblPairU64::new(1, 1);
                println!("step=0 u=1 v=1");
                for step in 1..=steps {
                    let status = qbl_kernel::refine(&mut pair);
                    println!(
                        "step={step} status={} u={} v={}",
                        status_name(status),
                        pair.u,
                        pair.v
                    );
                    if !status.is_ok() {
                        return ExitCode::FAILURE;
                    }
                }
                Ok(())
            }
            Err(error) => Err(error),
        },
        "inspect" => match parse_state(args) {
            Ok(state) => inspect_text(&state),
            Err(error) => Err(error),
        },
        "step" => match parse_state(args) {
            Ok(mut state) => step_text(&mut state),
            Err(error) => Err(error),
        },
        "trace" => match parse_u64(args.next(), "transitions") {
            Ok(transitions) => run_trace(transitions),
            Err(error) => Err(error),
        },
        "record-trace" => match parse_u64(args.next(), "transitions") {
            Ok(transitions) => run_record_trace(transitions),
            Err(error) => Err(error),
        },
        "orthad-trace" => match parse_u64(args.next(), "transitions") {
            Ok(transitions) => run_orthad_trace(transitions),
            Err(error) => Err(error),
        },
        "snapshot-save" => match (
            parse_u64(args.next(), "transitions"),
            args.next().ok_or_else(|| "missing path".to_owned()),
        ) {
            (Ok(transitions), Ok(path)) => {
                run_snapshot_save(transitions, PathBuf::from(path))
            }
            (Err(error), _) | (_, Err(error)) => Err(error),
        },
        "snapshot-inspect" => match args.next() {
            Some(path) => run_snapshot_inspect(PathBuf::from(path)),
            None => Err("missing path".to_owned()),
        },
        "snapshot-resume" => match (
            args.next().ok_or_else(|| "missing path".to_owned()),
            parse_u64(args.next(), "more-transitions"),
        ) {
            (Ok(path), Ok(transitions)) => {
                run_snapshot_resume(PathBuf::from(path), transitions)
            }
            (Err(error), _) | (_, Err(error)) => Err(error),
        },
        "first-domain-inspect" => first_domain_inspect(),
        "self-test" => run_self_test(),
        _ => {
            usage();
            Err(format!("unknown command: {command}"))
        }
    };

    match result {
        Ok(()) => ExitCode::SUCCESS,
        Err(error) => {
            eprintln!("error: {error}");
            ExitCode::FAILURE
        }
    }
}
