#include "InputManager/ElevatorManager.h"
#include <frc/smartdashboard/SmartDashboard.h>

void ElevatorManager::HandleInput(RobotControlData &RobotControlData) {
    if (RobotControlData.elevatorInput.rezero) {
        m_Elevator.Rezero();
    }
    m_Elevator.MoveElevatorToPos(RobotControlData.elevatorInput.Level, RobotControlData.elevatorInput.manualMode, RobotControlData.elevatorInput.dir);
    frc::SmartDashboard::PutNumber("encoder pos", m_Elevator.GetElevatorRot());
    frc::SmartDashboard::PutNumber("second encoder pos", m_Elevator.GetBElevatorRot());

};

void ElevatorManager::ResetState() {
    // m_Elevator.ResetState();
}
