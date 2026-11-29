#include "ControllerInterface.h"
#include <frc/smartdashboard/SmartDashboard.h>
#include <iostream>
#include <string>

void ControllerInterface::UpdateRobotControlData(RobotControlData &controlData) {
    UpdateSwerveInput(controlData);
    UpdatePigeonInput(controlData);
    UpdateShooter(controlData);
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
void ControllerInterface::UpdateShooter(RobotControlData &controlData)
{
    controlData.shootingInputs.Shooting = m_copilot.GetRightTriggerAxis() > 0.5;
    /*if(m_copilot.GetRightTriggerAxis()>0.5)
    {
        controlData.shootingInputs.Shooting = true;
    }
    else
    {
        controlData.shootingInputs.Shooting = false;
    }*/
}