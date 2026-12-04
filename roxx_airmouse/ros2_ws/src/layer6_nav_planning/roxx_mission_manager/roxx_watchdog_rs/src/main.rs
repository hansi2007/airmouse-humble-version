mod blackbox_log;
mod cbf_margin_guard;
mod failsafe_fsm;

use cbf_margin_guard::{clamp_velocity_cbf, ArenaBounds};
use failsafe_fsm::{next_state_on_failsafe, FailsafeTrigger, MissionState};

fn main() {
    let bounds = ArenaBounds::default();
    let clamped = clamp_velocity_cbf(14.8, 7.5, 2.3, 0.8, 0.0, 0.5, &bounds);
    let fs = next_state_on_failsafe(MissionState::Exploration, FailsafeTrigger::C2Loss);
    println!("ROXX Rust Watchdog ready | CBF={:?} | C2Loss->{:?}", clamped, fs);
}
