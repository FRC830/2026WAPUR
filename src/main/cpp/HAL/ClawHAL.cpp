#include "HAL/ClawHAL.h"

void Claw::ClawIntake(double dir){
    if(dir == 1){
        m_clawMotorA.Set(dir * m_speed);
        m_clawMotorB.Set(-dir * m_speed); 
    }else{
        m_clawMotorA.Set(dir * m_Rspeed);
        m_clawMotorB.Set(-dir * m_Rspeed); 
    }
}