/*
 * FreeModbus Libary: Coskun ERGAN LPOS STM32 Application
 * Copyright (C) 2010 Christian Walter <cwalter@embedded-solutions.at>
 *
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *   notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *   notice, this list of conditions and the following disclaimer in the
 *   documentation and/or other materials provided with the distribution.
 * 3. The name of the author may not be used to endorse or promote products
 *   derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR ``AS IS'' AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * IF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
 * NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 * File: $Id$
 */

/* ----------------------- System includes ----------------------------------*/

/* ----------------------- Modbus includes ----------------------------------*/
#include "..\port\port.h"
#include "..\modbus\include\mb.h"
#include "..\modbus\include\mbport.h"

/* ----------------------- Defines ------------------------------------------*/
static struct tc_module tc2_instance;

static uint16_t Count_Value;

/* ----------------------- Static variables ---------------------------------*/
//static uint32_t Timer_Period;
//static uint8_t Timer_Sparse_Count;

/******************************************************************/
static void tc_callback_to_timeout(struct tc_module *const module_inst)
{
    uint8_t bTaskWoken = MB_FALSE;

    bTaskWoken = pxMBPortCBTimerExpired();

    if(bTaskWoken == MB_TRUE)
    {
        //msg.data = eMODBUS_TASKWOKEN;
    }

    tc_set_count_value(module_inst, Count_Value);
}
/******************************************************************/
uint8_t xMBPortTimersInit(uint16_t usTim1Timerout50us)
{
    struct tc_config config_tc;

    Count_Value = 0xFFFF - (usTim1Timerout50us * 50);

    tc_get_config_defaults(&config_tc);
    config_tc.clock_prescaler = TC_CLOCK_PRESCALER_DIV4; // 1MHz Timer each step 1 uS
    config_tc.counter_size    = TC_COUNTER_SIZE_16BIT;
    config_tc.counter_16_bit.value = Count_Value;

    tc_init(&tc2_instance, TC2, &config_tc);
    tc_enable(&tc2_instance);

    tc_register_callback(
        &tc2_instance,
        tc_callback_to_timeout,
        TC_CALLBACK_OVERFLOW);
    tc_enable_callback(&tc2_instance, TC_CALLBACK_OVERFLOW);

    NVIC_SetPriority(TC2_IRQn, SYSTEM_INTERRUPT_PRIORITY_LEVEL_3);	 // low prio.

    return MB_TRUE;
}

void vMBPortTimersEnable()
{
    tc_set_count_value(&tc2_instance, 0);
    tc_start_counter(&tc2_instance);
}

void vMBPortTimersDisable()
{
    tc_stop_counter(&tc2_instance);
}

void vMBPortTimerClose(void)
{
    tc_stop_counter(&tc2_instance);
}

void vMBPortTimersDelay(uint16_t usTimeOutMS)
{
    delay_ms(usTimeOutMS);
}

