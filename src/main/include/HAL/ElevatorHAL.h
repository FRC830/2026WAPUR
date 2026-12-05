#pragma once

#include <ctre/phoenix6/controls/MotionMagicVoltage.hpp>
#include <ctre/phoenix6/TalonFX.hpp>
#include "CanConfig.h"
#include "MechanismConfig.h"
#include <ctre/phoenix6/configs/Configuration.hpp>
#include <ctre/phoenix6/controls/Follower.hpp>

class Elevator {
    public:
        Elevator();
        ~Elevator() = default;

        void MoveElevatorToPos(int level, bool manualmode, int dir);
        void MoveByInc(int dir);
        void Rezero();
        bool IsElevatorAtLevel(int wanted);
        double GetElevatorRot();
        double GetBElevatorRot();
        void ToLevel1();
        void ToLevel2();
        void ToLevel3();
        void ToLevel4();


    private:
        ctre::phoenix6::hardware::TalonFX m_elevatorA{ELEVATOR_MOTOR_A_ID};
        ctre::phoenix6::hardware::TalonFX m_elevatorB{ELEVATOR_MOTOR_B_ID};


        ctre::phoenix6::controls::MotionMagicVoltage m_request{0_tr};
        ctre::phoenix6::controls::Follower
            m_followerRequest {
                ELEVATOR_MOTOR_A_ID,
                ctre::phoenix6::signals::MotorAlignmentValue::Opposed
            };


        static constexpr double kSpoolDiameter = 1.5; //Need to be changed to actual diameter of spool
        static constexpr double kGearRatio = 10.0; //Needt to be changed to actual gear ratio of elevator
        static constexpr double kSpoolCircumference = kSpoolDiameter * 3.14159265359;

        static constexpr double kMaxHeight = 50.0; //Need to be changed to actual max height of elevator
        
        double level0 = 0.0;
        double level1 = 1.0;
        double level2 = 36.13;
        double level3 = 62.14;
        double level4 = 86.15;
        units::angle::turn_t convertrot{level0};

        // Set by Rezero() to the raw motor position (in turns) at the moment
        // the copilot rezeros the elevator (e.g. after pushing it down to its
        // hard stop). Every level height, and the max-height clamp, is offset
        // by this value so they stay correct relative to wherever "the
        // bottom" actually is, instead of assuming the motor's raw 0 is it.
        double m_zeroOffset = 0.0;

        int level = 0;


};
