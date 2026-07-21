use alloc::vec::Vec;

use crate::{CoreError, LiftedState, TickReceipt, TickWorkspace};

#[derive(Debug, Eq, PartialEq)]
pub struct RunOutcome {
    state: LiftedState,
    receipts: Vec<TickReceipt>,
}

impl RunOutcome {
    #[must_use]
    pub const fn state(&self) -> &LiftedState {
        &self.state
    }

    #[must_use]
    pub fn receipts(&self) -> &[TickReceipt] {
        &self.receipts
    }

    #[must_use]
    pub fn into_parts(self) -> (LiftedState, Vec<TickReceipt>) {
        (self.state, self.receipts)
    }
}

#[derive(Debug, Eq, PartialEq)]
pub struct RunFailure {
    state: LiftedState,
    receipts: Vec<TickReceipt>,
    error: CoreError,
}

impl RunFailure {
    #[must_use]
    pub const fn state(&self) -> &LiftedState {
        &self.state
    }

    #[must_use]
    pub fn receipts(&self) -> &[TickReceipt] {
        &self.receipts
    }

    #[must_use]
    pub const fn error(&self) -> &CoreError {
        &self.error
    }

    #[must_use]
    pub fn into_parts(self) -> (LiftedState, Vec<TickReceipt>, CoreError) {
        (self.state, self.receipts, self.error)
    }
}

pub fn run_ticks(
    mut state: LiftedState,
    ticks: usize,
    workspace: &mut TickWorkspace,
) -> Result<RunOutcome, RunFailure> {
    let mut receipts = Vec::new();
    if receipts.try_reserve_exact(ticks).is_err() {
        return Err(RunFailure {
            state,
            receipts,
            error: CoreError::Allocation,
        });
    }

    for _ in 0..ticks {
        match state.tick(workspace) {
            Ok(outcome) => {
                let (next_state, receipt) = outcome.into_parts();
                receipts.push(receipt);
                state = next_state;
            }
            Err(error) => {
                return Err(RunFailure {
                    state,
                    receipts,
                    error,
                });
            }
        }
    }

    Ok(RunOutcome { state, receipts })
}
