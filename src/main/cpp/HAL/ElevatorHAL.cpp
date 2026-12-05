#include "HAL/ElevatorHAL.h"
#include <units/angle.h>
#include <units/angular_velocity.h>
#include <algorithm>

using namespace units::literals; 

Elevator::Elevator() {
    // in init function
    ctre::phoenix6::configs::TalonFXConfiguration talonFXConfigs{};

    // set slot 0 gains
    auto& slot0Configs = talonFXConfigs.Slot0;

    slot0Configs.kP = 1.2; // A position error of 2.5 rotations results in 12 V output
    slot0Configs.kI = 0.0; // no output for integrated error
    slot0Configs.kD = 0.0; // A velocity error of 1 rps results in 0.1 V outputs
    slot0Configs.kG = 0.0;
    slot0Configs.GravityType = ctre::phoenix6::signals::GravityTypeValue::Elevator_Static;


    // set Motion Magic settings
    auto& motionMagicConfigs = talonFXConfigs.MotionMagic;
    units::angular_velocity::turns_per_second_t temprps{80.0}; //previous velocity was 120
    motionMagicConfigs.MotionMagicCruiseVelocity = temprps;// Target cruise velocity of 80 rps
    units::angular_acceleration::turns_per_second_squared_t tempacc{150.0}; //previous accel was 200
    motionMagicConfigs.MotionMagicAcceleration = tempacc; // Target acceleration of 160 rps/s (0.5 seconds)
    units::angular_jerk::turns_per_second_cubed_t tempjerk{1600.0};
    motionMagicConfigs.MotionMagicJerk = tempjerk; // Target jerk of 1600 rps/s/s (0.1 seconds)

    m_elevatorA.GetConfigurator().Apply(motionMagicConfigs);

    m_elevatorB.SetControl(m_followerRequest);
}
#include <iostream>


void Elevator::MoveElevatorToPos(int level, bool manual, int dir){
    
    if(manual){
        convertrot += units::angle::turn_t(dir);
    }
    else{
        // Every level is an offset from wherever Rezero() last captured as
        // the bottom (level1 == bottom of the elevator, level0 == "don't move").
        if (level == 1)
        {
            convertrot = units::angle::turn_t(level1 + m_zeroOffset);
        }
        else if (level == 2)
        {
            convertrot = units::angle::turn_t(level2 + m_zeroOffset);
        }
        else if (level == 3)
        {
            convertrot = units::angle::turn_t(level3 + m_zeroOffset);
        }
        else if (level == 4)
        {
            convertrot = units::angle::turn_t(level4 + m_zeroOffset);
        }
    }
    // Level 0 means "no level requested" and normally holds the elevator still,
    // but a manual nudge (bumper) doesn't request a level at all, so it must
    // still be allowed to move even though level == 0 here.
    if (level != 0 || manual)
    {
        double maxHeight = ratbot::MAX_ELEVATOR_HEIGHT + m_zeroOffset;
        if (convertrot.value() > maxHeight)
        {
            convertrot = (units::angle::turn_t)(maxHeight);
        }
        m_elevatorA.SetControl(m_request.WithPosition(convertrot));
        m_elevatorB.SetControl(ctre::phoenix6::controls::Follower{ELEVATOR_MOTOR_A_ID, ctre::phoenix6::signals::MotorAlignmentValue::Opposed});
    }
    // m_elevatorB.SetControl(ctre::phoenix6::controls::Follower{ELEVATOR_MOTOR_A_ID, ctre::phoenix6::signals::MotorAlignmentValue::Aligned});
}

// void Elevator::ToLevel1(){
//     MoveElevatorToPos(1); //Placeholder
//     level = 1;
// }

// void Elevator::ToLevel2(){
//     MoveElevatorToPos(2); //Placeholder
//     level = 2;
// }

// void Elevator::ToLevel3(){
//     MoveElevatorToPos(3); //Placeholder
//     level = 3;
// }

// void Elevator::ToLevel4(){
//     MoveElevatorToPos(4); //Placeholder
//     level = 4;
// }

void Elevator::Rezero(){
    // Capture the raw motor position right now (e.g. the elevator pushed
    // all the way down to its hard stop) as the new zero offset. Every
    // level height and the max-height clamp get this offset added in
    // MoveElevatorToPos, so they stay correct relative to the real bottom
    // without ever touching the motor's own position sensor.
    m_zeroOffset = m_elevatorA.GetPosition().GetValue().value();

    // Rezeroing recalibrates the coordinate system, but by itself it
    // doesn't tell the motor controller anything -- whatever absolute
    // target it was last actively commanded to (e.g. a level requested
    // before the driver let go and pushed the elevator down) is still
    // being pursued, completely unaware the offset just changed. Re-home
    // convertrot to level0 (now == the current actual position, since
    // m_zeroOffset was just set to it) and re-issue the control request so
    // the elevator holds right here instead of continuing to chase that
    // stale target the moment it's let go.
    convertrot = units::angle::turn_t(level0 + m_zeroOffset);
    m_elevatorA.SetControl(m_request.WithPosition(convertrot));
    m_elevatorB.SetControl(ctre::phoenix6::controls::Follower{ELEVATOR_MOTOR_A_ID, ctre::phoenix6::signals::MotorAlignmentValue::Opposed});
}

double Elevator::GetElevatorRot(){
    return m_elevatorA.GetPosition().GetValue().value();
}
double Elevator::GetBElevatorRot(){
    return m_elevatorB.GetPosition().GetValue().value();
}
bool Elevator::IsElevatorAtLevel(int wanted){
    double current = (m_elevatorA.GetPosition().GetValue().value() / kGearRatio) * kSpoolCircumference;
    return wanted == current;
}
