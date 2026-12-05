#include "ControllerInterface.h"
#include <frc/smartdashboard/SmartDashboard.h>
#include <iostream>
#include <string>

void ControllerInterface::UpdateRobotControlData(RobotControlData &controlData)
{
    UpdateSwerveInput(controlData);
    UpdatePigeonInput(controlData);
    UpdateClawInput(controlData);
    UpdateElevatorInput(controlData);
    UpdateStates(controlData);

    frc::SmartDashboard::PutString("Current State", controlData.states.Scoring ? "Scoring" : (controlData.states.Intaking ? "Intaking" : "Idle"));
    frc::SmartDashboard::PutString("Elevator Level", controlData.states.Level1 ? "Level 1" : (controlData.states.Level2 ? "Level 2" : (controlData.states.Level3 ? "Level 3" : (controlData.states.Level4 ? "Level 4" : "Level 0"))));
    frc::SmartDashboard::PutString("Elevator nudging", controlData.elevatorInput.manualMode ? "On" : "Off");
}

void ControllerInterface::UpdateSwerveInput(RobotControlData &controlData)
{

    controlData.swerveInput.xTranslation = -m_pilot.GetLeftY();
    controlData.swerveInput.yTranslation = -m_pilot.GetLeftX();
    controlData.swerveInput.rotation = -m_pilot.GetRightX();
}

void ControllerInterface::UpdatePigeonInput(RobotControlData &controlData)
{
    controlData.resetPigeon.reset = m_pilot.GetStartButtonPressed();
}
#include <iostream>
void ControllerInterface::UpdateElevatorInput(RobotControlData &controlData)
{
    // Manual rezero: copilot Start button tells the elevator that wherever
    // it physically is right now (e.g. pushed down against its hard stop)
    // is the new zero. Levels and the max-height clamp are defined as
    // offsets from zero in the HAL, so they move with the rezero automatically.
    controlData.elevatorInput.rezero = m_copilot.GetStartButtonPressed();

    if (m_copilot.GetLeftBumperButtonPressed())
    {
        controlData.elevatorInput.dir = 1;
    }
    else if (m_copilot.GetRightBumperButtonPressed())
    {
        controlData.elevatorInput.dir = -1;
    }
    else
    {
        controlData.elevatorInput.dir = 0;
    }

    // Nudging and going to a level are mutually exclusive: whenever a bumper
    // is nudging the elevator, don't also request a level (Level 0 means "no
    // level requested"), so the nudge isn't immediately overridden by a
    // stale level target.
    controlData.elevatorInput.manualMode = controlData.elevatorInput.dir != 0;

    if (controlData.elevatorInput.manualMode)
    {
        controlData.elevatorInput.Level = 0;
        controlData.states.Level0 = true;
        controlData.states.Level1 = false;
        controlData.states.Level2 = false;
        controlData.states.Level3 = false;
        controlData.states.Level4 = false;

    }
    else if (controlData.states.Level1)
    {
        controlData.elevatorInput.Level = 1;
    }
    else if (controlData.states.Level2)
    {
        controlData.elevatorInput.Level = 2;
    }
    else if (controlData.states.Level3)
    {
        controlData.elevatorInput.Level = 3;
    }
    else if (controlData.states.Level4)
    {
        controlData.elevatorInput.Level = 4;
    }
    else
    {
        controlData.elevatorInput.Level = 0; // No level selected
    }
}
void ControllerInterface::UpdateClawInput(RobotControlData &controlData)
{
    if (controlData.states.Scoring)
    {

        controlData.clawInput.ClawState = -1;
        
    }
    else if (controlData.states.Intaking)
    {

        controlData.clawInput.ClawState = 1;
    
    }
    else
    {
        controlData.clawInput.ClawState = 0;
    
    }
}

void ControllerInterface::UpdateStates(RobotControlData &controlData)
{

    if (m_copilot.GetLeftTriggerAxis()>0.2) // Intaking
    {
        controlData.states.Intaking = true; // Ensure Intaking is false when Launching is toggled
        controlData.states.Scoring = false; // Ensure Scoring is false when Launching is toggled
        controlData.states.Level0 = false;
        controlData.states.Level1 = true;
        controlData.states.Level2 = false;
        controlData.states.Level3 = false;
        controlData.states.Level4 = false;
    }
    else if (m_copilot.GetRightTriggerAxis()>0.2)
    {                                        // Scoring
        controlData.states.Intaking = false; //
        controlData.states.Scoring = true;   // Ensure Scoring is false when Launching is toggled
    }
    else if (m_copilot.GetAButtonPressed())
    {
        controlData.states.Level0 = false;
        controlData.states.Level1 = true;
        controlData.states.Level2 = false;
        controlData.states.Level3 = false;
        controlData.states.Level4 = false;
  
    }
    else if (m_copilot.GetXButtonPressed())
    {
        controlData.states.Level0 = false;
        controlData.states.Level1 = false;
        controlData.states.Level2 = true;
        controlData.states.Level3 = false;
        controlData.states.Level4 = false;

    }
    else if (m_copilot.GetBButtonPressed())
    {
        controlData.states.Level0 = false;
        controlData.states.Level1 = false;
        controlData.states.Level2 = false;
        controlData.states.Level3 = true;
        controlData.states.Level4 = false;

    }
    else if (m_copilot.GetYButtonPressed())
    {
        controlData.states.Level0 = false;
        controlData.states.Level1 = false;
        controlData.states.Level2 = false;
        controlData.states.Level3 = false;
        controlData.states.Level4 = true;
 
    }
    else
    {
        controlData.states.Intaking = false;
        controlData.states.Scoring = false;
    }
}
