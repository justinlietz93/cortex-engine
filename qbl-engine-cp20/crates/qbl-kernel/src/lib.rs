#![no_std]

use qbl_abi::{
    QblCustodyStateU64, QblInspectStateU64, QblInspectionU64, QblPairU64,
    QblOrthadLocalStateU64, QblRetainedStateU64, QblStatus, QblTransitionU64,
    QblWideCustodyV0, QblWideLimbDemandV0, QblWideTransitionV0,
};

extern "C" {
    fn qbl_kernel_abi_version() -> u32;
    fn qbl_kernel_pair_size() -> u32;
    fn qbl_kernel_pair_align() -> u32;
    fn qbl_kernel_pair_u_offset() -> u32;
    fn qbl_kernel_pair_v_offset() -> u32;
    fn qbl_kernel_inspect_state_size() -> u32;
    fn qbl_kernel_inspect_state_align() -> u32;
    fn qbl_kernel_inspection_size() -> u32;
    fn qbl_kernel_inspection_align() -> u32;
    fn qbl_b_u64(pair: *mut QblPairU64) -> u32;
    fn qbl_inspect_u64(
        state: *const QblInspectStateU64,
        inspection: *mut QblInspectionU64,
    ) -> u32;
    fn qbl_kernel_transition_size() -> u32;
    fn qbl_kernel_transition_align() -> u32;
    fn qbl_kernel_retained_state_size() -> u32;
    fn qbl_kernel_retained_state_align() -> u32;
    fn qbl_kernel_orthad_axis_size() -> u32;
    fn qbl_kernel_orthad_axis_align() -> u32;
    fn qbl_kernel_orthad_local_state_size() -> u32;
    fn qbl_kernel_orthad_local_state_align() -> u32;
    fn qbl_step_u64(
        state: *mut QblCustodyStateU64,
        transition: *mut QblTransitionU64,
    ) -> u32;
    fn qbl_step_record_u64(
        state: *mut QblRetainedStateU64,
        transition: *mut QblTransitionU64,
    ) -> u32;
    fn qbl_step_orthad_local_u64(
        state: *mut QblOrthadLocalStateU64,
        transition: *mut QblTransitionU64,
    ) -> u32;
    fn qbl_snapshot_measure_u64(
        state: *const QblOrthadLocalStateU64,
        size_out: *mut u64,
    ) -> u32;
    fn qbl_snapshot_write_u64(
        state: *const QblOrthadLocalStateU64,
        buffer: *mut u8,
        capacity: u64,
        written_out: *mut u64,
    ) -> u32;
    fn qbl_snapshot_read_u64(
        buffer: *const u8,
        length: u64,
        state: *mut QblOrthadLocalStateU64,
    ) -> u32;
    fn qbl_snapshot_crc64_ecma(bytes: *const u8, length: u64) -> u64;
    fn qbl_step_wide_v0(
        state: *mut QblWideCustodyV0,
        provisioned_pair_limbs: u32,
        transition: *mut QblWideTransitionV0,
        demand: *mut QblWideLimbDemandV0,
    ) -> u32;
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct AbiProbe {
    pub version: u32,
    pub pair_size: u32,
    pub pair_align: u32,
    pub u_offset: u32,
    pub v_offset: u32,
    pub inspect_state_size: u32,
    pub inspect_state_align: u32,
    pub inspection_size: u32,
    pub inspection_align: u32,
    pub transition_size: u32,
    pub transition_align: u32,
    pub retained_state_size: u32,
    pub retained_state_align: u32,
    pub orthad_axis_size: u32,
    pub orthad_axis_align: u32,
    pub orthad_local_state_size: u32,
    pub orthad_local_state_align: u32,
}

pub fn abi_probe() -> AbiProbe {
    unsafe {
        AbiProbe {
            version: qbl_kernel_abi_version(),
            pair_size: qbl_kernel_pair_size(),
            pair_align: qbl_kernel_pair_align(),
            u_offset: qbl_kernel_pair_u_offset(),
            v_offset: qbl_kernel_pair_v_offset(),
            inspect_state_size: qbl_kernel_inspect_state_size(),
            inspect_state_align: qbl_kernel_inspect_state_align(),
            inspection_size: qbl_kernel_inspection_size(),
            inspection_align: qbl_kernel_inspection_align(),
            transition_size: qbl_kernel_transition_size(),
            transition_align: qbl_kernel_transition_align(),
            retained_state_size: qbl_kernel_retained_state_size(),
            retained_state_align: qbl_kernel_retained_state_align(),
            orthad_axis_size: qbl_kernel_orthad_axis_size(),
            orthad_axis_align: qbl_kernel_orthad_axis_align(),
            orthad_local_state_size: qbl_kernel_orthad_local_state_size(),
            orthad_local_state_align: qbl_kernel_orthad_local_state_align(),
        }
    }
}

pub fn refine(pair: &mut QblPairU64) -> QblStatus {
    QblStatus(unsafe { qbl_b_u64(pair as *mut QblPairU64) })
}

pub fn inspect(
    state: &QblInspectStateU64,
    inspection: &mut QblInspectionU64,
) -> QblStatus {
    QblStatus(unsafe {
        qbl_inspect_u64(
            state as *const QblInspectStateU64,
            inspection as *mut QblInspectionU64,
        )
    })
}


pub fn step(
    state: &mut QblCustodyStateU64,
    transition: &mut QblTransitionU64,
) -> QblStatus {
    QblStatus(unsafe {
        qbl_step_u64(
            state as *mut QblCustodyStateU64,
            transition as *mut QblTransitionU64,
        )
    })
}

pub fn step_record(
    state: &mut QblRetainedStateU64,
    transition: &mut QblTransitionU64,
) -> QblStatus {
    QblStatus(unsafe {
        qbl_step_record_u64(
            state as *mut QblRetainedStateU64,
            transition as *mut QblTransitionU64,
        )
    })
}

pub fn step_orthad_local(
    state: &mut QblOrthadLocalStateU64,
    transition: &mut QblTransitionU64,
) -> QblStatus {
    QblStatus(unsafe {
        qbl_step_orthad_local_u64(
            state as *mut QblOrthadLocalStateU64,
            transition as *mut QblTransitionU64,
        )
    })
}

pub fn step_wide(
    state: &mut QblWideCustodyV0,
    provisioned_pair_limbs: u32,
    transition: &mut QblWideTransitionV0,
    demand: &mut QblWideLimbDemandV0,
) -> QblStatus {
    QblStatus(unsafe {
        qbl_step_wide_v0(
            state as *mut QblWideCustodyV0,
            provisioned_pair_limbs,
            transition as *mut QblWideTransitionV0,
            demand as *mut QblWideLimbDemandV0,
        )
    })
}

pub fn snapshot_measure(
    state: &QblOrthadLocalStateU64,
) -> Result<usize, QblStatus> {
    let mut size = 0_u64;
    let status = QblStatus(unsafe {
        qbl_snapshot_measure_u64(
            state as *const QblOrthadLocalStateU64,
            &mut size as *mut u64,
        )
    });
    if status.is_ok() {
        usize::try_from(size).map_err(|_| QblStatus::OVERFLOW)
    } else {
        Err(status)
    }
}

pub fn snapshot_write(
    state: &QblOrthadLocalStateU64,
    buffer: &mut [u8],
) -> Result<usize, QblStatus> {
    let mut written = 0_u64;
    let status = QblStatus(unsafe {
        qbl_snapshot_write_u64(
            state as *const QblOrthadLocalStateU64,
            buffer.as_mut_ptr(),
            buffer.len() as u64,
            &mut written as *mut u64,
        )
    });
    if status.is_ok() {
        usize::try_from(written).map_err(|_| QblStatus::OVERFLOW)
    } else {
        Err(status)
    }
}

pub fn snapshot_read(
    buffer: &[u8],
    state: &mut QblOrthadLocalStateU64,
) -> QblStatus {
    QblStatus(unsafe {
        qbl_snapshot_read_u64(
            buffer.as_ptr(),
            buffer.len() as u64,
            state as *mut QblOrthadLocalStateU64,
        )
    })
}

pub fn snapshot_crc64(bytes: &[u8]) -> u64 {
    unsafe { qbl_snapshot_crc64_ecma(bytes.as_ptr(), bytes.len() as u64) }
}

#[cfg(test)]
mod tests {
    use super::*;
    use qbl_abi::{QblInspectStateU64, QblInspectionU64};

    #[test]
    fn assembly_matches_reference_on_bounded_cp2_surface() {
        for domain in 0..=4_u64 {
            let phase_positions = 6_u64 << domain;
            for local_position in 0..phase_positions {
                for u in 1..=32_u64 {
                    for v in u..=32_u64 {
                        let state = QblInspectStateU64::new(
                            domain,
                            local_position,
                            local_position + domain,
                            u,
                            v,
                        );
                        let mut assembly = QblInspectionU64::default();
                        let mut reference = QblInspectionU64::default();
                        let assembly_status = inspect(&state, &mut assembly);
                        let reference_status =
                            qbl_reference::inspect(&state, &mut reference);
                        assert_eq!(assembly_status, reference_status);
                        assert_eq!(assembly, reference);
                    }
                }
            }
        }
    }

    #[test]
    fn terminal_crossing_uses_current_anchor() {
        let state = QblInspectStateU64::new(0, 5, 5, 34, 55);
        let mut inspection = QblInspectionU64::default();
        assert!(inspect(&state, &mut inspection).is_ok());
        assert_eq!(inspection.primitive, 1);
        assert_eq!(inspection.reason, 2);
        assert_eq!(inspection.current_product_lo, 1870);
        assert_eq!(inspection.candidate_product_lo, 4895);
    }
    #[test]
    fn canonical_cp3_trace_and_no_fixed_64_event() {
        let mut state = QblCustodyStateU64::new(0, 0, 0, 1, 1);
        let mut word = [0_u8; 64];
        let mut transition = QblTransitionU64::default();
        for (index, letter) in word.iter_mut().enumerate() {
            assert!(step(&mut state, &mut transition).is_ok());
            *letter = match transition.primitive {
                1 => b'B',
                2 => b'Q',
                3 => b'L',
                value => panic!("unexpected primitive {value}"),
            };
            if index == 14 {
                assert_eq!((state.domain, state.local_position), (1, 0));
                assert_eq!((state.u, state.v), (55, 89));
                assert_eq!(state.quarter_turns, 5);
            }
        }
        assert_eq!(word[63], b'B');
        assert_eq!((state.domain, state.local_position), (2, 8));
        assert_eq!((state.u, state.v), (63_245_986, 102_334_155));
        assert_eq!(state.quarter_turns, 24);
    }

    #[test]
    fn canonical_cp4_packed_history() {
        let mut bytes = [0_u8; 4];
        let mut state = QblRetainedStateU64::new(
            0, 0, 0, 1, 1, bytes.as_mut_ptr(), 16, 0,
        );
        let mut transition = QblTransitionU64::default();
        for _ in 0..15 {
            assert!(step_record(&mut state, &mut transition).is_ok());
        }
        assert_eq!(state.word_length, 15);
        assert_eq!(bytes, [0x69, 0x65, 0x96, 0x35]);
        assert_eq!((state.domain, state.local_position), (1, 0));
        assert_eq!((state.u, state.v), (55, 89));
    }


    #[test]
    fn native_wordless_snapshot_roundtrip() {
        use qbl_abi::{QblOrthadAxisU128, QblOrthadLocalStateU64};

        let mut source_axes = [QblOrthadAxisU128::default(); 8];
        source_axes[0] = QblOrthadAxisU128::identity(1, 0);
        let mut source = QblOrthadLocalStateU64::new(
            0, 0, 0, 1, 1, source_axes.as_mut_ptr(), 8, 1,
        );
        let mut receipt = QblTransitionU64::default();
        for _ in 0..45 {
            assert!(step_orthad_local(&mut source, &mut receipt).is_ok());
            receipt = QblTransitionU64::default();
        }

        let size = snapshot_measure(&source).unwrap();
        assert_eq!(size, 216);
        let mut bytes = [0_u8; 216];
        assert_eq!(snapshot_write(&source, &mut bytes).unwrap(), 216);

        let mut target_axes = [QblOrthadAxisU128::default(); 8];
        target_axes[0] = QblOrthadAxisU128::identity(1, 0);
        let mut target = QblOrthadLocalStateU64::new(
            0, 0, 0, 1, 1, target_axes.as_mut_ptr(), 8, 1,
        );
        assert!(snapshot_read(&bytes, &mut target).is_ok());
        assert_eq!(
            (target.u, target.v, target.domain, target.local_position,
             target.quarter_turns, target.axis_count),
            (317_811, 514_229, 2, 0, 16, 3)
        );
        assert_eq!(&target_axes[..3], &source_axes[..3]);
    }

    #[test]
    fn transient_primitive_mutates_local_orthad_without_word() {
        use qbl_abi::{
            QblOrthadAxisU128, QblOrthadLocalStateU64, QBL_ORTHAD_AXIS_ACTIVE,
            QBL_ORTHAD_AXIS_LATCHED,
        };
        let mut axes = [QblOrthadAxisU128::default(); 8];
        axes[0] = QblOrthadAxisU128::identity(1, 0);
        let mut state = QblOrthadLocalStateU64::new(
            0, 0, 0, 1, 1, axes.as_mut_ptr(), axes.len() as u64, 1,
        );
        let mut receipt = QblTransitionU64::default();
        for _ in 0..15 {
            assert!(step_orthad_local(&mut state, &mut receipt).is_ok());
            receipt = QblTransitionU64::default();
        }
        assert_eq!((state.domain, state.axis_count), (1, 2));
        assert_eq!(axes[0].origin_product_lo, 1);
        assert_eq!(axes[0].current_product_lo, 4895);
        assert_eq!(axes[0].phase_quadrant, 1);
        assert_eq!(axes[0].flags, QBL_ORTHAD_AXIS_LATCHED);
        assert_eq!(axes[1].origin_product_lo, 4895);
        assert_eq!(axes[1].current_product_lo, 4895);
        assert_eq!(axes[1].phase_quadrant, 0);
        assert_eq!(axes[1].flags, QBL_ORTHAD_AXIS_ACTIVE);
    }

}
