#include "InputManager/ElevatorManager.h"
#include <frc/smartdashboard/SmartDashboard.h>

void ElevatorManager::HandleInput(RobotControlData &RobotControlData) {
    if (RobotControlData.elevatorInput.rezero) {
        m_Elevator.Rezero();

        // Rezero() just commanded the elevator to hold at its current
        // position, but states.LevelN is sticky and ControllerInterface
        // doesn't clear it on rezero -- if a level was still selected, it
        // would immediately override that hold on the very next
        // MoveElevatorToPos call below (same tick), and keep getting
        // re-requested on every later tick too. Cancel it here instead.
        RobotControlData.elevatorInput.Level = 0;
        RobotControlData.states.Level0 = true;
        RobotControlData.states.Level1 = false;
        RobotControlData.states.Level2 = false;
        RobotControlData.states.Level3 = false;
        RobotControlData.states.Level4 = false;
    }
    m_Elevator.MoveElevatorToPos(RobotControlData.elevatorInput.Level, RobotControlData.elevatorInput.manualMode, RobotControlData.elevatorInput.dir);
    frc::SmartDashboard::PutNumber("encoder pos", m_Elevator.GetElevatorRot());
    frc::SmartDashboard::PutNumber("second encoder pos", m_Elevator.GetBElevatorRot());

};

void ElevatorManager::ResetState() {
    // m_Elevator.ResetState();
}
