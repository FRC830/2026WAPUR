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
    frc::SmartDashboard::PutString("Manual mode", controlData.states.ManualMode ? "On" : "Off");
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
    if (controlData.states.ManualMode)
    {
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
    }
    else
    {
        if (controlData.states.Level1)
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
    controlData.elevatorInput.manualMode = controlData.states.ManualMode;
}
void ControllerInterface::UpdateClawInput(RobotControlData &controlData)
{
    if(!controlData.states.ManualMode){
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
    else if (m_copilot.GetBackButtonPressed())
    {
        controlData.states.Level0 = true;
        controlData.states.Level1 = false;
        controlData.states.Level2 = false;
        controlData.states.Level3 = false;
        controlData.states.Level4 = false;
        controlData.states.ManualMode = !controlData.states.ManualMode;
    }
    else
    {
        controlData.states.Intaking = false;
        controlData.states.Scoring = false;
    }
}