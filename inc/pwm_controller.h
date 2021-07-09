/*
 *  GTM PWM Controller Header
 *
 *  Created on: july 08, 2021
 *
 *  Author: Coskun ERGAN
 */

#ifndef PWM_CONTROLLER_H
#define PWM_CONTROLLER_H

#include <asf.h>

#define PWM_MIN_LIMIT      500// ~10.8uS
#define PWM_PERIOD_MAX    2500  // timeout ~20KHz min
#define PWM_PERIOD_MIN    1250  // ~38KHz max
#define PWM_MAX_LIMIT      900   //222V 1600W

#define FAIL_COUNT_LIMIT  25
#define PERIOD_TUNNING_TRY_COUNT  200
// #define PERIOD_FAIL_COUNT_LIMIT 50

#define VIN_CONVERT_TO_VOLT(x)  ((((x >> 4) * 89) - 67195) >> 10)

#define VCE_CONVERT_TO_VOLT(x)  ((((x >> 4) * 89) - 67195) >> 10)

#define POWER_COEF_A (933472) // denenecek
#define POWER_COEF_B (933472) // denenecek

#define FB_ISR_PIN_A  PORT_PA24
#define FB_ISR_PIN_B  PORT_PA09

#define SET_PWM_PERIOD_A(per) (tcc_instance.hw->COUNT16.CC[0].reg = per) 
#define SET_PWM_PERIOD_B(per) (tc_instance.hw->COUNT16.CC[0].reg = per) 

#define SET_PULSE_WIDTH_A(width) (tcc_instance.hw->COUNT16.CC[0].reg = width) 
#define SET_PULSE_WIDTH_B(width) (tc_instance.hw->COUNT16.CC[1].reg = width) 

#define PWM_COUNTER_RESTART_B() tc_instance.hw->COUNT16.CTRLBSET.reg = TC_CTRLBSET_CMD(TC_CTRLBSET_CMD_RETRIGGER_Val)

#define PWM_TRIG_EVENT_ENABLE_A()   \
    Eic *const eic = EIC_INSTS;     \
    eic->EVCTRL.reg |= 0x10; // event on ChA
    
#define PWM_TRIG_EVENT_DISABLE_A()  \
    Eic *const eic = EIC_INSTS;     \
    eic->EVCTRL.reg &= ~0x10; // event off ChA
    
#define PWM_TRIG_EVENT_ENABLE_B()   \
    Eic *const eic = EIC_INSTS;     \
    eic->EVCTRL.reg |= 0x80; // event on ChB
    
#define PWM_TRIG_EVENT_DISABLE_B()  \
    Eic *const eic = EIC_INSTS;     \
    eic->EVCTRL.reg &= ~0x80; // event off ChB

typedef enum
{
    PERIOD_TUNNING = 0,
    TRIGGER_CHECK,
    STARTING_DONE
} Starting_Step_t;

typedef union
{
    uint16_t Value;
    struct
    {
        uint8_t Burning	    : 1;
        uint8_t PanDedect	  : 1;
        uint8_t PeriodStep 	: 1;
        uint8_t DeadTime 	: 1;
        uint8_t TrigReasonTimeout      : 1;
        uint8_t TrigReasonMemory       : 1;
        uint8_t StartingStep   : 2;
    };
} Burner_Flag_t;

void Pwm_Controller_Init(void);
void BurnerSystemTick(void);
void Procces_Burner(void);

void ChA_Timeout(void);
void ChA_Callback(void);
void ChA_FB_ISR(void);

void ChB_Timeout(void);
void ChB_Callback(void);
void ChB_FB_ISR(void);

#endif /* PWM_CONTROLLER_H */

