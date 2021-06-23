/*
 *  GTM PI Controller Header
 *
 *  Created on: jun 17, 2021
 *
 *  Author: Coskun ERGAN
 */

#ifndef PI_CONTROLLER_H
#define PI_CONTROLLER_H

#include <asf.h>

typedef struct
{
    int32_t Kp;
    int32_t Ki;
    int32_t limMin;
    int32_t limMax;
    int32_t integrator;
    int32_t prevError;
    int32_t out;
} PI_Controller;

void PI_Interger_Init(PI_Controller *pi);
int32_t PI_Interger_Update(PI_Controller *pi, int32_t setpoint, int32_t measurement);

#endif /* PI_CONTROLLER_H */
