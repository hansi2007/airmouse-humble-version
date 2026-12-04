#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum MissionState {
    Disarmed,
    PreflightCheck,
    Ready,
    AutonomousArming,
    Takeoff,
    Exploration,
    SurvivorDetection,
    ReturnToHome,
    PrecisionLanding,
    Landed,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum FailsafeTrigger {
    LowBattery,
    C2Loss,
    GeofenceBreach,
    OperatorAbortOrEstop,
    RecallCommand,
}

pub fn next_state_on_failsafe(current: MissionState, trigger: FailsafeTrigger) -> MissionState {
    match trigger {
        FailsafeTrigger::OperatorAbortOrEstop => MissionState::Landed,
        FailsafeTrigger::LowBattery | FailsafeTrigger::C2Loss | FailsafeTrigger::RecallCommand => {
            match current {
                MissionState::Disarmed | MissionState::PreflightCheck | MissionState::Ready => MissionState::Disarmed,
                _ => MissionState::ReturnToHome,
            }
        }
        FailsafeTrigger::GeofenceBreach => MissionState::ReturnToHome,
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn test_failsafe_rth() {
        assert_eq!(next_state_on_failsafe(MissionState::Exploration, FailsafeTrigger::LowBattery), MissionState::ReturnToHome);
        assert_eq!(next_state_on_failsafe(MissionState::Exploration, FailsafeTrigger::OperatorAbortOrEstop), MissionState::Landed);
    }
}
