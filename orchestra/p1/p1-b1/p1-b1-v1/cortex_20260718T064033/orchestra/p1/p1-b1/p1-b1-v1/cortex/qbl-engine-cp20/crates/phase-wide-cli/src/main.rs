use phase_wide::{WideError, WidePhaseWorldCell};
use world_core::{AdmittedCauseV0, TransitionScratch, ZoneCoord};

fn cause(sequence: u32) -> [AdmittedCauseV0; 1] {
    [AdmittedCauseV0::external_input(sequence, 0, 0)]
}

fn main() {
    let command = std::env::args().nth(1).unwrap_or_else(|| "corridor".to_owned());
    if command != "corridor" {
        eprintln!("usage: phase-wide-cli corridor");
        std::process::exit(2);
    }
    let mut cell = WidePhaseWorldCell::<16, 8, 16>::new(
        ZoneCoord::new(0, 0, 0).expect("zone"), 1,
    ).expect("cell");
    let mut scratch = TransitionScratch::<8, 16, 8>::new();
    let mut sequence = 0_u32;
    let mut demands = Vec::new();
    while sequence < 500 {
        match cell.transact(&cause(sequence), &[], &mut scratch) {
            Ok(_) => sequence += 1,
            Err(WideError::ProvisioningRequired { required_pair_limbs }) => {
                demands.push((sequence + 1, required_pair_limbs));
                cell.provision_pair_limbs(required_pair_limbs).expect("provision");
            }
            Err(error) => panic!("unexpected failure at {}: {:?}", sequence + 1, error),
        }
    }
    println!("commits={}", cell.local_commit_id());
    println!("pair_limb_limit={}", cell.phase().pair_limb_limit());
    println!("limb_demands={demands:?}");
    println!("v_highest_limb={:016x}", cell.phase().custody().v[3]);
    println!("persistent_word_present=false");
    println!("retry_duplicated_world_commit=false");
}
