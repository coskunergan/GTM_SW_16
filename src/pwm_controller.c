/*
 *  GTM PWM Controller
 *
 *  Created on: July 08, 2021
 *
 *  Author: Coskun ERGAN
 */

#include "pwm_controller.h"
#include "pi_controller.h"

PI_Controller PI_ChannelA =
{
    .Kp = 512,
    .Ki = 16,
    .limMin = PWM_MIN_LIMIT,
    .limMax = PWM_MAX_LIMIT
};
PI_Controller PI_ChannelB =
{
    .Kp = 512,
    .Ki = 16,
    .limMin = PWM_MIN_LIMIT,
    .limMax = PWM_MAX_LIMIT
};
PI_Controller PI_NTC_CoolerA =
{
    .Kp = 256,
    .Ki = 128,
    .limMin = PWM_MIN_LIMIT,
    .limMax = PWM_MAX_LIMIT
};
PI_Controller PI_NTC_CoolerB =
{
    .Kp = 256,
    .Ki = 128,
    .limMin = PWM_MIN_LIMIT,
    .limMax = PWM_MAX_LIMIT
};
PI_Controller PI_NTC_PlateA =
{
    .Kp = 256,
    .Ki = 128,
    .limMin = PWM_MIN_LIMIT,
    .limMax = PWM_MAX_LIMIT
};
PI_Controller PI_NTC_PlateB =
{
    .Kp = 256,
    .Ki = 128,
    .limMin = PWM_MIN_LIMIT,
    .limMax = PWM_MAX_LIMIT
};

extern uint16_t Adc_Buffer[NUMBEROFADC];

extern struct tc_module tc_instance;
extern struct tcc_module tcc_instance;

extern uint16_t Get_MeasurePower_ChA(void);
extern uint16_t Get_MeasurePower_ChB(void);

extern uint16_t Get_TeperaturePlate_ChA(void);
extern uint16_t Get_TeperaturePlate_ChB(void);

extern uint16_t Get_TeperatureIGBT_ChA(void);
extern uint16_t Get_TeperatureIGBT_ChB(void);

extern uint16_t Get_Vce_Voltage_ChA(void);
extern uint16_t Get_Vce_Voltage_ChB(void);

extern uint16_t Get_Vin_Voltage(void);

static volatile uint16_t Soft_StartA = 0;
static volatile uint16_t Soft_StartB = 0;
static volatile uint16_t Soft_StopA = 0;
static volatile uint16_t Soft_StopB = 0;

static volatile uint32_t Pulse_Width_A = 0;
static volatile uint32_t Pulse_Width_B = 0;

static volatile uint16_t Set_PowerA = 0;
static volatile uint16_t Set_PowerB = 0;

static volatile uint16_t Act_PowerA = 0;
static volatile uint16_t Act_PowerB = 0;

static volatile uint16_t PeriodA = PWM_PERIOD_MAX;
static volatile uint16_t PeriodB = PWM_PERIOD_MAX;

static volatile  uint8_t FailCountA = 0;
static volatile  uint8_t FailCountB = 0;

static volatile  uint16_t DeadTimeA = 1000;
static volatile  uint16_t DeadTimeB = 1000;

static volatile Burner_Flag_t BurnerA;
static volatile Burner_Flag_t BurnerB;

uint16_t DebugFail = 0;
uint16_t PeriodMem = 0;
/******************************************************************/
/******************************************************************/
/******************************************************************/
void Pwm_Controller_Init(void)
{
    eMB_AddReadWriteReg((void *)&Set_PowerA, 21, 1);

    eMB_AddReadWriteReg((void *)&PeriodA, 26, 1);
    eMB_AddReadWriteReg((void *)&Pulse_Width_A, 9, 1);

    eMB_AddReadWriteReg((void *)&Set_PowerB, 22, 1);

    eMB_AddReadWriteReg((void *)&Pulse_Width_B, 10, 1);
    eMB_AddReadWriteReg((void *)&PeriodB, 27, 1);

    eMB_AddReadWriteReg((void *)&DebugFail, 28, 1);
    eMB_AddReadWriteReg((void *)&PeriodMem, 29, 1);

    BurnerA.PanDedect = SET;
    BurnerB.PanDedect = SET;
}
/******************************************************************/
void ChA_Timeout(void)
{
    if(PeriodA < PWM_PERIOD_MAX - 1)
    {
        PeriodA += 2;
    }
}
/******************************************************************/
void ChA_Callback(void)
{
//    Eic *const eic = EIC_INSTS;
//    if(PIN_GET(FB_ISR_PIN_A) || (PeriodStabilityA < 1000))
//    {
//        eic->EVCTRL.reg |= 0x10; // event on ChA
//    }
//    else
//    {
//        eic->EVCTRL.reg &= ~0x10; // event off ChA
//        FailCountA++;
//    }
}
/******************************************************************/
void ChA_Start(void)
{
//    PeriodStabilityA = 0;
//    PeriodA = PWM_PERIOD_MAX;
//    PI_Interger_Init(&PI_ChannelA);
//    Pulse_Width_A = PWM_MIN_LIMIT;
//    // peripheral açilirken pinin düsmemesi için gerekli islemler!
//    tcc_set_compare_value(&tcc_instance, 1, 0);
//    tcc_restart_counter(&tcc_instance);
//    (PORT->Group[0]).PMUX[12].reg = 0x50; // pin periph. on PA25
//    (PORT->Group[0]).PINCFG[25].reg = 0x01; // pin periph. on	PA25
//    tcc_instance.hw->CC[1].reg = Pulse_Width_A;
//    tcc_restart_counter(&tcc_instance);
}
/******************************************************************/
void ChA_Stop(void)
{
//    PIN_HIGH(PORT_PA25);
//    (PORT->Group[0]).PMUX[12].reg = 0x0; // pin periph. off PA24
//    (PORT->Group[0]).PINCFG[25].reg = 0x0; // pin periph. off PA24
//    tcc_stop_counter(&tcc_instance);
}
/******************************************************************/
void ChA_FB_ISR(void)
{
//    Eic *const eic = EIC_INSTS;
//    //---------------
//    if(PeriodStabilityA > 999)
//    {
//        eic->EVCTRL.reg &= ~0x10; // event off
//    }
//    if(PeriodA > PWM_PERIOD_MIN)
//    {
//        PeriodA--;
//    }
    //---------------
}
/******************************************************************/
/******************************************************************/
/******************************************************************/

/******************************************************************/
/******************************************************************/
/******************************************************************/

/******************************************************************/
/******************************************************************/
/******************************************************************/

/******************************************************************/
/******************************************************************/
/******************************************************************/
void ChB_Timeout(void)
{
    if(PeriodB < PWM_PERIOD_MAX - 1)
    {
        PeriodB += 2;
        SET_PWM_PERIOD_B(PeriodB);
    }
    if(BurnerB.StartingStep == PERIOD_TUNNING)
    {
        if(FailCountB > 0)
        {
            if(--FailCountB == 0)
            {
                BurnerB.StartingStep = TRIGGER_CHECK;
                FailCountB = FAIL_COUNT_LIMIT / 2;
                PeriodMem = PeriodB;             
            }
        }
    }
    BurnerB.DeadTime = RESET;

}
/******************************************************************/
void ChB_Callback(void) // ChB period timer 3/4 ISR
{
    switch(BurnerB.StartingStep)
    {
        case PERIOD_TUNNING:
            PWM_TRIG_EVENT_ENABLE_B();
            BurnerB.DeadTime = RESET;
            break;
        case TRIGGER_CHECK:
            if(BurnerB.PeriodStep == RESET)
            {
                BurnerB.PeriodStep = SET;
                SET_PULSE_WIDTH_B(PeriodB - (PeriodB >> 2));
            }
            else
            {
                SET_PULSE_WIDTH_B(Pulse_Width_B);
                BurnerB.DeadTime = RESET;
                PWM_TRIG_EVENT_ENABLE_B();
                //-------------------
                if(PIN_GET(FB_ISR_PIN_B))
                {
                    if(FailCountB > 0)
                    {
                        FailCountB--;
                    }
                }
                else
                {
                    if(++FailCountB > FAIL_COUNT_LIMIT)
                    {
                        DeadTimeB = 1000;
                        DebugFail = 1;
                    }
                }
                if(FailCountB == 0)
                {
                    BurnerB.StartingStep = STARTING_DONE;                    
                }
                //-------------------
            }
            break;
        case STARTING_DONE:
            if(BurnerB.PeriodStep == RESET)
            {
                BurnerB.PeriodStep = SET;
                SET_PULSE_WIDTH_B(PeriodB - (PeriodB >> 2));
            }
            else            
            {        
                SET_PULSE_WIDTH_B(Pulse_Width_B);
                BurnerB.DeadTime = RESET;
                PWM_TRIG_EVENT_ENABLE_B();
                //-----------------------                
                if(PIN_GET(FB_ISR_PIN_B))
                {
                    if(FailCountB > 0)
                    {
                        FailCountB--;
                    }
                }
                else
                {
                    if(++FailCountB > FAIL_COUNT_LIMIT)
                    {
                        DeadTimeB = 1000;
                        DebugFail = 2;
                    }
                }
                //-----------------------
            }
            break;
        default:
            break;
    }
}
/******************************************************************/
void ChB_FB_ISR(void)
{
    if(PeriodB > PWM_PERIOD_MIN)
    {
        PeriodB--;
        SET_PWM_PERIOD_B(PeriodB);
    }
    if(BurnerB.DeadTime == RESET)
    {
        BurnerB.DeadTime = SET;
        PWM_TRIG_EVENT_DISABLE_B();
        BurnerB.PeriodStep = RESET;
        SET_PULSE_WIDTH_B(Pulse_Width_B);
    }
}
/******************************************************************/
void Procces_Burner(void)
{
    //-----------------------
    if((DeadTimeA > 0) || ((Set_PowerA == 0) && (BurnerA.Burning == SET)))
    {
        BurnerA.Burning = RESET;
    }
    else if((Set_PowerA > 0) && (BurnerA.Burning == RESET) && (BurnerA.PanDedect == SET))
    {
        BurnerA.Burning = SET;
    }
    //-----------------------
    if((DeadTimeB > 0) || ((Set_PowerB == 0) && (BurnerB.Burning == SET)))
    {
        BurnerB.Burning = RESET;
        Pulse_Width_B = 0;
        SET_PULSE_WIDTH_B(Pulse_Width_B);
        BurnerB.StartingStep = PERIOD_TUNNING;
        FailCountB = PERIOD_TUNNING_TRY_COUNT;
        PWM_COUNTER_RESTART_B();
    }
    else if((Set_PowerB > 0) && (BurnerB.Burning == RESET) && (BurnerB.PanDedect == SET))
    {
        BurnerB.Burning = SET;
        PeriodB = PWM_PERIOD_MAX;
        SET_PWM_PERIOD_B(PeriodB);
        Pulse_Width_B = PWM_MIN_LIMIT;
        SET_PULSE_WIDTH_B(Pulse_Width_B);
        BurnerB.StartingStep = PERIOD_TUNNING;
        PI_Interger_Init(&PI_ChannelB);
        BurnerB.TrigReasonTimeout = SET;
        PWM_TRIG_EVENT_ENABLE_B();        
        BurnerB.PeriodStep = RESET;
        PWM_COUNTER_RESTART_B();
    }
    //-----------------------
    tcc_instance.hw->CC[1].reg = Pulse_Width_A;
    tcc_instance.hw->CC[2].reg = (PeriodA - (PeriodA >> 2));
    tcc_instance.hw->PER.reg = PeriodA;
}
/******************************************************************/
void BurnerSystemTick(void)
{
    if((BurnerA.Burning == SET) && (BurnerA.StartingStep == STARTING_DONE))
    {
        if(Set_PowerA > Act_PowerA)
        {
            Act_PowerA++;
        }
        else if(Set_PowerA < Act_PowerA)
        {
            Act_PowerA--;
        }
        Pulse_Width_A = PI_Interger_Update(&PI_ChannelA, Act_PowerA, Get_MeasurePower_ChA());
    }
    else
    {
        Act_PowerA = 0;
    }
    //-------------------------
    if((BurnerB.Burning == SET) && (BurnerB.StartingStep == STARTING_DONE))
    {
        if(Set_PowerB > Act_PowerB)
        {
            Act_PowerB++;
        }
        else if(Set_PowerB < Act_PowerB)
        {
            Act_PowerB--;
        }
        Pulse_Width_B = PI_Interger_Update(&PI_ChannelB, Act_PowerB, Get_MeasurePower_ChB());
    }
    else
    {
        Act_PowerB = 0;
    }
    //----------------------------
    if(DeadTimeA)
    {
        DeadTimeA--;
    }
    if(DeadTimeB)
    {
        DeadTimeB--;
    }
    // static uint16_t time = 0;
    // if(time++ == 1000)
    // {
    //     Set_PowerB = 0;
    // }
    // if(time > 2000)
    // {
    //     time = 0;
    //     Set_PowerB = 1000;
    // }
}
/******************************************************************/
/******************************************************************/
/******************************************************************/
