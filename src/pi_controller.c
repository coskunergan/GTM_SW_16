/*
 *  GTM PI Controller
 *
 *  Created on: jun 17, 2021
 *
 *  Author: Coskun ERGAN
 */

#include "pi_controller.h"

/******************************************************************/
/******************************************************************/
/******************************************************************/
void PI_Interger_Init(PI_Controller *pi)
{
    pi->integrator = 0;
    pi->prevError = 0;
    pi->out = 0;
		pi->limMax <<= PI_CONTROL_FACTOR;
		pi->limMin <<= PI_CONTROL_FACTOR;
}
/******************************************************************/
int32_t PI_Interger_Update(PI_Controller *pi, uint32_t setpoint, uint32_t measurement)
{
    int32_t limMaxInt;
    int32_t limMinInt;
    int32_t error;
    int32_t proportional;

    setpoint <<= PI_CONTROL_FACTOR;
	
    measurement <<= PI_CONTROL_FACTOR;

    error = (int32_t)setpoint - (int32_t)measurement;

    proportional = (error * pi->Kp);

    pi->integrator = pi->integrator + (error + pi->prevError) * pi->Ki;

    //---------------
    if(pi->limMax > proportional)
    {
        limMaxInt = pi->limMax - proportional;
    }
    else
    {
        limMaxInt = 0;
    }
    //---------------
    if(pi->limMin < proportional)
    {
        limMinInt = pi->limMin - proportional;
    }
    else
    {
        limMinInt = 0;
    }
    //---------------
    if(pi->integrator > limMaxInt)
    {
        pi->integrator = limMaxInt;
    }
    else if(pi->integrator < limMinInt)
    {
        pi->integrator = limMinInt;
    }
    //---------------

    pi->out = proportional + pi->integrator;
				
    //---------------
    if(pi->out > pi->limMax)
    {
        pi->out = pi->limMax;
    }
    else if(pi->out < pi->limMin)
    {
        pi->out = pi->limMin;
    }
    //---------------
		
		pi->out >>= PI_CONTROL_FACTOR;

    pi->prevError = error;

    return pi->out;
}
/******************************************************************/
/******************************************************************/
/******************************************************************/

