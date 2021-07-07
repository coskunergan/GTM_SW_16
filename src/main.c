/*
 *  GTM Induction Driver
 *
 *  Created on: Feb 25, 2021
 *
 *  Author: Coskun ERGAN
 */

#include <asf.h>
#include "pi_controller.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    ePNTC_ADC = 0,
    eCURR1_ADC,
    eVCE1_ADC,
    eNTC1_ADC,
    eVIN_ADC,
    eCURR2_ADC,
    eVCE2_ADC,
    eNTC2_ADC,
    NUMBEROFADC
} ADC_List_t;

#define PWM_MIN_LIMIT      50   // ~10.8uS
#define PWM_PERIOD_MAX    3000   // timeout
#define PWM_PERIOD_MIN    1200
//#define PWM_MAX_LIMIT    800   // ~17.2uS //222V 1100W
#define PWM_MAX_LIMIT      900   //222V 1600W
//#define PWM_MAX_LIMIT    700   // ~14.8uS   //222V 950W

#define FAIL_COUNT_LIMIT  25

#define VIN_CONVERT_TO_VOLT(x)  ((((x >> 4) * 89) - 67195) >> 10)

#define POWER_COEF_A (933472) // denenecek
#define POWER_COEF_B (933472) // denenecek

static uint16_t raw_result;
static uint16_t Adc_Buffer[NUMBEROFADC];

static uint16_t Adc_Plate_A;
static uint16_t Adc_Plate_B;

static volatile uint16_t Soft_StartA = 0;
static volatile uint16_t Soft_StartB = 0;
static volatile uint16_t Emc_Stop = 1;
static volatile uint16_t HV_Dedect = 0;

static volatile uint32_t Pulse_Width_A = 0;
static volatile uint32_t Pulse_Width_B = 0;

static volatile uint16_t Measure_PowerA = 0;
static volatile uint16_t Measure_PowerB = 0;

static volatile uint16_t Set_PowerA = 0;
static volatile uint16_t Set_PowerB = 0;

static volatile uint16_t Act_PowerA = 0;
static volatile uint16_t Act_PowerB = 0;

static volatile uint16_t Soft_StopA = 0;
static volatile uint16_t Soft_StopB = 0;

static volatile uint16_t PeriodA = PWM_PERIOD_MAX;
static volatile uint16_t PeriodB = PWM_PERIOD_MAX;

static volatile uint16_t Vin_Volt = 0;

static volatile  uint16_t FailCountA = 0;
static volatile  uint16_t FailCountB = 0;

static volatile uint16_t PeriodStabilityA = 0;
static volatile uint16_t PeriodStabilityB = 0;

static struct tc_module tc_instance;
static struct tcc_module tcc_instance;
static struct adc_module adc_instance;
static struct adc_config conf_adc;

struct extint_events extint_event_conf_chA;
struct extint_events extint_event_conf_chB;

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
#define PIN_INPUT(x)  	((PORT->Group[0]).DIRCLR.reg = x)
#define PIN_OUTPUT(x)  	((PORT->Group[0]).DIRSET.reg = x)

#define PIN_HIGH(x)  	((PORT->Group[0]).OUTSET.reg = x)
#define PIN_LOW(x)  	((PORT->Group[0]).OUTCLR.reg = x)
#define PIN_TOGGLE(x) ((PORT->Group[0]).OUTTGL.reg = x)
#define PIN_GET(x)  	(((PORT->Group[0]).IN.reg & x) == x)

/******************************************************************/
/******************************************************************/
/******************************************************************/
static void tcc_chA_timeout(struct tcc_module *const module_inst) // ChA period end timeout
{
    if(PeriodA < PWM_PERIOD_MAX - 1)
    {
        PeriodA += 2;
    }
}
/******************************************************************/
static void tcc_callback_to_chA(struct tc_module *const module_inst) // ChA period timer 3/4 ISR
{
    Eic *const eic = EIC_INSTS;
    if(PIN_GET(PORT_PA24) || (PeriodStabilityA < 1000))
    {
        eic->EVCTRL.reg |= 0x10; // event on ChA
    }
    else
    {
        eic->EVCTRL.reg &= ~0x10; // event off ChA
        FailCountA++;
    }
}
/******************************************************************/
//static uint8_t StabilityStateA = 0;
//static uint8_t StabilityStateB = 0;
static uint8_t StabilityReadyA = 0;
static uint8_t StabilityReadyB = 0;
static uint8_t StartingStepB = 0;
static uint8_t PeriodStepB = 0;
/******************************************************************/
void ChB_Restart(void)
{
    Eic *const eic = EIC_INSTS;
    PeriodB = PWM_PERIOD_MAX;
    tc_instance.hw->COUNT16.CC[0].reg = PeriodB;
    Pulse_Width_B	= PWM_MIN_LIMIT;
    tc_instance.hw->COUNT16.CC[1].reg = Pulse_Width_B;
    StartingStepB = 0;
}
/******************************************************************/
static void tc_chB_timeout(struct tc_module *const module_inst)
{
    Eic *const eic = EIC_INSTS;
    if(PeriodB < PWM_PERIOD_MAX - 1)
    {
        PeriodB += 2;
        tc_instance.hw->COUNT16.CC[0].reg = PeriodB;
//        if(FailCountB < FAIL_COUNT_LIMIT)
//        {
//            FailCountB++;
//        }
//        if(FailCountB == FAIL_COUNT_LIMIT)
//        {
//            ChB_Restart();
//        }
    }
    if(StartingStepB == 0)
    {
        StartingStepB = 1;
        FailCountB = FAIL_COUNT_LIMIT;
    }
}
/******************************************************************/
static void tc_callback_to_chB(struct tc_module *const module_inst) // ChB period timer 3/4 ISR
{
    Eic *const eic = EIC_INSTS;

    if(StartingStepB == 0)
    {
        return;
    }

    if(PeriodStepB == 0)
    {
        PeriodStepB = 1;
        tc_instance.hw->COUNT16.CC[1].reg = (PeriodB - (PeriodB >> 2));
    }
    else
    {
        tc_instance.hw->COUNT16.CC[1].reg = Pulse_Width_B;
        if(StartingStepB == 1)
        {
            eic->EVCTRL.reg |= 0x80; // event on ChB
            if(PIN_GET(PORT_PA09))
            {
                if(FailCountB > 0)
                {
                    FailCountB--;
                }
            }
            else
            {
                if(FailCountB < FAIL_COUNT_LIMIT)
                {
                    FailCountB++;
                }
            }
            if(FailCountB == 0)
            {
                StartingStepB = 2;
            }
        }
        else
        {
            if(PIN_GET(PORT_PA09))
            {
                eic->EVCTRL.reg |= 0x80; // event on ChB
                if(FailCountB > 0)
                {
                    FailCountB--;
                }
            }
            else
            {
                eic->EVCTRL.reg &= ~0x80; // event off ChB
                if(FailCountB < FAIL_COUNT_LIMIT)
                {
                    FailCountB++;
                }
            }
            if(FailCountB == FAIL_COUNT_LIMIT)
            {
                ChB_Restart();
            }
        }
    }

//    PIN_HIGH(PORT_PA08);
//    PIN_LOW(PORT_PA08);
}
/******************************************************************/
static void extint_A_callback(void) {}
static void extint_B_callback(void) {}
static void extint_HV_callback(void) {}
void EIC_Handler(void)
{
    Eic *const eic = EIC_INSTS;

    if(EIC->INTFLAG.reg & (0x1 << 4)) // ChA Falling Trig Pin ISR
    {
        EIC->INTFLAG.reg = (0x1 << 4);
        //---------------
        if(PeriodStabilityA > 999)
        {
            eic->EVCTRL.reg &= ~0x10; // event off
        }
        if(PeriodA > PWM_PERIOD_MIN)
        {
            PeriodA--;
        }
        //---------------
    }
    else if(EIC->INTFLAG.reg & (0x1 << 7)) // ChB Falling Trig Pin ISR
    {
        EIC->INTFLAG.reg = (0x1 << 7);
        //---------------
        if(StartingStepB == 2)
        {
            eic->EVCTRL.reg &= ~0x80; // event off
        }
        else
        {
            eic->EVCTRL.reg |= 0x80; // event on
        }
        PeriodStepB = 0;
        tc_instance.hw->COUNT16.CC[1].reg = Pulse_Width_B;
        if(PeriodB > PWM_PERIOD_MIN)
        {
            PeriodB--;
            tc_instance.hw->COUNT16.CC[0].reg = PeriodB;
        }
//        PIN_HIGH(PORT_PA08);
//        PIN_LOW(PORT_PA08);
        //---------------
    }
    else if(EIC->INTFLAG.reg & (0x1 << 6)) // High Voltage Trig Pin ISR
    {
        EIC->INTFLAG.reg = (0x1 << 6);
        //---------------
        HV_Dedect = 1;
        Emc_Stop = 1;

        PIN_HIGH(PORT_PA25);
        (PORT->Group[0]).PMUX[12].reg = 0x0; // pin periph. off PA24
        (PORT->Group[0]).PINCFG[25].reg = 0x0; // pin periph. off PA24

        PIN_HIGH(PORT_PA16);
        (PORT->Group[0]).PMUX[8].reg = 0x0; // pin periph. off PA16
        (PORT->Group[0]).PINCFG[16].reg = 0x0; // pin periph. off PA16
        //---------------
    }
}
/******************************************************************/
void PI_Calculator(void) // total ~20uSn for 48MHz
{
    volatile int32_t temp;
//    //-------------------------------
//    Vin_Volt = VIN_CONVERT_TO_VOLT(Adc_Buffer[eVIN_ADC]);
//    //-------------------------------
//    //Measure_PowerA = (Adc_Buffer[eCURR1_ADC] * Adc_Buffer[eVIN_ADC]) / POWER_COEF_A;

//    //-------------------------------

//    //-------------------------------
//    temp = PI_Interger_Update(&PI_NTC_CoolerA, temp, Measure_PowerB);
//    //-------------------------------
//    temp = PI_Interger_Update(&PI_NTC_CoolerB, temp, Measure_PowerB);
//    //-------------------------------
//    temp = PI_Interger_Update(&PI_NTC_PlateA, temp, Measure_PowerB);
//    //-------------------------------
//    temp = PI_Interger_Update(&PI_NTC_PlateB, temp, Measure_PowerB);
//    //-------------------------------
}
/******************************************************************/
void SysTick_Handler(void)
{
    //-------------------------
    if(StabilityReadyA == 2)
    {
        if(Set_PowerA > Act_PowerA)
        {
            Act_PowerA++;
        }
        else if(Set_PowerA < Act_PowerA)
        {
            Act_PowerA--;
        }
    }
    else
    {
        Act_PowerA = 0;
    }
    //-------------------------
    if(PeriodStabilityB == 2)
    {
        if(Set_PowerB > Act_PowerB)
        {
            Act_PowerB++;
        }
        else if(Set_PowerB < Act_PowerB)
        {
            Act_PowerB--;
        }
    }
    else
    {
        Act_PowerB = 0;
    }
    //-------------------------
    if(Emc_Stop == 0)
    {
        PIN_TOGGLE(PORT_PA28);
    }
    //-------------------------
}
/******************************************************************/
static void adc_complete_callback(struct adc_module *const module)
{
    static uint8_t Plate_Switch = 0;
    static ADC_List_t ADCs = ePNTC_ADC;
    ADC_List_t LastReadADC;
    volatile int32_t temp;

    Adc_Buffer[ADCs] = raw_result;
    if(ADCs == ePNTC_ADC)
    {
        Plate_Switch++;
        if(Plate_Switch == 127)
        {
            Adc_Plate_A = Adc_Buffer[ePNTC_ADC];
            //PIN_LOW(PORT_PA23);
            //PIN_OUTPUT(PORT_PA23);// coskun TEST
            //PIN_INPUT(PORT_PA22);
        }
        else if(Plate_Switch == 255)
        {
            Adc_Plate_B = Adc_Buffer[ePNTC_ADC];
            //PIN_LOW(PORT_PA22);
            //PIN_OUTPUT(PORT_PA22);// coskun TEST
            //PIN_INPUT(PORT_PA23);
        }
    }
    LastReadADC = ADCs;
    ADCs++;
    ADCs %= NUMBEROFADC;
    switch(ADCs)
    {
        case ePNTC_ADC:
            adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN7);
            break;
        case eCURR1_ADC:
            adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN2);
            break;
        case eVCE1_ADC:
            adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN1);
            break;
        case eNTC1_ADC:
            adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN0);
            break;
        case eVIN_ADC:
            adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN6);
            break;
        case eCURR2_ADC:
            adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN3);
            break;
        case eVCE2_ADC:
            adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN4);
            break;
        case eNTC2_ADC:
            adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN5);
            break;
        default:
            break;
    }
    if((ADCs == eCURR1_ADC) || (ADCs == eCURR2_ADC))
    {
        adc_set_gain(&adc_instance, ADC_GAIN_FACTOR_8X);
    }
    else if((ADCs == eVCE1_ADC) || (ADCs == eVCE2_ADC))
    {
        adc_set_gain(&adc_instance, ADC_GAIN_FACTOR_1X);
    }
    adc_read_buffer_job(&adc_instance, &raw_result, 1);
    //----------------------------
    switch(LastReadADC)
    {
        case ePNTC_ADC:

            break;
        case eCURR1_ADC:
            Measure_PowerA = (Adc_Buffer[eCURR1_ADC] * Adc_Buffer[eVIN_ADC]) / POWER_COEF_A;
            Pulse_Width_A = PI_Interger_Update(&PI_ChannelA, Act_PowerA, Measure_PowerA);
            break;
        case eVCE1_ADC:

            break;
        case eNTC1_ADC:

            break;
        case eVIN_ADC:
            Vin_Volt = VIN_CONVERT_TO_VOLT(Adc_Buffer[eVIN_ADC]);
            break;
        case eCURR2_ADC:
            Measure_PowerB = (Adc_Buffer[eCURR2_ADC] * Adc_Buffer[eVIN_ADC]) / POWER_COEF_B;
            //Pulse_Width_B = PI_Interger_Update(&PI_ChannelB, Act_PowerB, Measure_PowerB);
            break;
        case eVCE2_ADC:

            break;
        case eNTC2_ADC:

            break;
        default:
            break;
    }
}
/******************************************************************/
/******************************************************************/
/******************************************************************/
static void configure_tcc(void)
{
    struct tcc_config config_tcc;

    tcc_reset(&tcc_instance);
    tcc_get_config_defaults(&config_tcc, TCC0);
    config_tcc.counter.clock_source = GCLK_GENERATOR_0;
    config_tcc.counter.oneshot = false;
    config_tcc.double_buffering_enabled  = false;
    config_tcc.compare.wave_polarity[0] = TCC_WAVE_POLARITY_0;
    config_tcc.compare.wave_polarity[1] = TCC_WAVE_POLARITY_1;
    config_tcc.compare.wave_polarity[2] = TCC_WAVE_POLARITY_0;
    config_tcc.compare.wave_polarity[3] = TCC_WAVE_POLARITY_0;
    config_tcc.counter.clock_prescaler = TCC_CLOCK_PRESCALER_DIV1;
    config_tcc.counter.period = PWM_PERIOD_MAX;
    config_tcc.compare.match[TCC_MATCH_CAPTURE_CHANNEL_0] = 0;
    config_tcc.compare.match[TCC_MATCH_CAPTURE_CHANNEL_1] = 1;
    config_tcc.compare.match[TCC_MATCH_CAPTURE_CHANNEL_2] = 0;
    config_tcc.compare.match[TCC_MATCH_CAPTURE_CHANNEL_3] = 0;
    config_tcc.compare.wave_generation = TCC_WAVE_GENERATION_SINGLE_SLOPE_PWM;
    config_tcc.compare.channel_function[TCC_MATCH_CAPTURE_CHANNEL_0] = TCC_CHANNEL_FUNCTION_COMPARE;
    config_tcc.pins.enable_wave_out_pin[TCC_MATCH_CAPTURE_CHANNEL_0] = false;
    config_tcc.compare.channel_function[TCC_MATCH_CAPTURE_CHANNEL_1] = TCC_CHANNEL_FUNCTION_COMPARE;
    config_tcc.pins.enable_wave_out_pin[TCC_MATCH_CAPTURE_CHANNEL_1] = true;

    config_tcc.pins.wave_out_pin[1] = PIN_PA25F_TCC0_WO5;
    config_tcc.pins.wave_out_pin_mux[1] = MUX_PA25F_TCC0_WO5;

    tcc_init(&tcc_instance, TCC0, &config_tcc);

    tcc_register_callback(&tcc_instance, tcc_chA_timeout, TCC_CALLBACK_OVERFLOW);
    tcc_enable_callback(&tcc_instance, TCC_CALLBACK_OVERFLOW);

    tcc_register_callback(&tcc_instance, tcc_callback_to_chA, TCC_CALLBACK_CHANNEL_2);
    tcc_enable_callback(&tcc_instance, TCC_CALLBACK_CHANNEL_2);

    struct tcc_events tcc_events =
    {
        .on_input_event_perform_action[0] = true,
        .input_config[0].modify_action = true,
        .input_config[0].action = TCC_EVENT_ACTION_RETRIGGER
    };
    tcc_enable_events(&tcc_instance, &tcc_events);

    memset(&extint_event_conf_chA, 0, sizeof(struct extint_events));
    extint_event_conf_chA.generate_event_on_detect[4] = true;
    extint_enable_events(&extint_event_conf_chA);

    struct events_config config;
    events_get_config_defaults(&config);

    struct events_resource event_res;

    memset(&event_res, 0, sizeof(struct events_resource));

    events_get_config_defaults(&config);
    config.generator      = EVSYS_ID_GEN_EIC_EXTINT_4; // sag PA25 ex4
    config.edge_detect    = EVENTS_EDGE_DETECT_NONE;
    config.path           = EVENTS_PATH_ASYNCHRONOUS;
    events_allocate(&event_res, &config);

    events_attach_user(&event_res, EVSYS_ID_USER_TCC0_EV_0);

    tcc_enable(&tcc_instance);

    NVIC_SetPriority(TCC0_IRQn, SYSTEM_INTERRUPT_PRIORITY_LEVEL_0); // very high prio.
}
/******************************************************************/
static void configure_tc(void)
{
    struct tc_config config_tc;

    tc_get_config_defaults(&config_tc);
    config_tc.clock_prescaler = TC_CLOCK_PRESCALER_DIV1;
    config_tc.wave_generation = TC_WAVE_GENERATION_MATCH_PWM;
    config_tc.counter_size    = TC_COUNTER_SIZE_16BIT;
    config_tc.oneshot = false;
    config_tc.run_in_standby           = true;
    config_tc.waveform_invert_output   = TC_WAVEFORM_INVERT_OUTPUT_CHANNEL_1;
    config_tc.pwm_channel[1].enabled   = true;
    config_tc.pwm_channel[1].pin_mux   = MUX_PA23E_TC1_WO1;
    config_tc.pwm_channel[1].pin_out   = PIN_PA23E_TC1_WO1;
    config_tc.count_direction          = TC_COUNT_DIRECTION_UP;
    config_tc.counter_16_bit.value     = 0;
    config_tc.counter_16_bit.compare_capture_channel[1] = 0;
    config_tc.counter_16_bit.compare_capture_channel[0] = PWM_PERIOD_MAX;
    tc_init(&tc_instance, TC1, &config_tc);

    tc_register_callback(&tc_instance, tc_chB_timeout, TC_CALLBACK_CC_CHANNEL0);
    tc_enable_callback(&tc_instance, TC_CALLBACK_CC_CHANNEL0);

    tc_register_callback(&tc_instance, tc_callback_to_chB, TC_CALLBACK_CC_CHANNEL1);
    tc_enable_callback(&tc_instance, TC_CALLBACK_CC_CHANNEL1);

    struct tc_events conf_tcev;

    conf_tcev.event_action = TC_EVENT_ACTION_RETRIGGER;
    conf_tcev.generate_event_on_compare_channel[0] = true;
    conf_tcev.generate_event_on_compare_channel[1] = false;
    conf_tcev.generate_event_on_overflow           = true;
    conf_tcev.invert_event_input                   = false;
    conf_tcev.on_event_perform_action              = true;

    tc_enable_events(&tc_instance, &conf_tcev);

    memset(&extint_event_conf_chB, 0, sizeof(struct extint_events));
    extint_event_conf_chB.generate_event_on_detect[7] = true;
    extint_enable_events(&extint_event_conf_chB);

    struct events_config config;
    events_get_config_defaults(&config);

    struct events_resource event_res;

    memset(&event_res, 0, sizeof(struct events_resource));

    events_get_config_defaults(&config);
    config.generator      = EVSYS_ID_GEN_EIC_EXTINT_7;  // sol P08 ex7
    config.edge_detect    = EVENTS_EDGE_DETECT_NONE;
    config.path           = EVENTS_PATH_ASYNCHRONOUS;
    events_allocate(&event_res, &config);

    events_attach_user(&event_res, EVSYS_ID_USER_TC1_EVU);

    tc_start_counter(&tc_instance);

    tc_enable(&tc_instance);

    NVIC_SetPriority(TC1_IRQn, SYSTEM_INTERRUPT_PRIORITY_LEVEL_0); // very high prio.
}
/******************************************************************/
static void configure_wdt(void)
{
    struct wdt_conf config_wdt;

    if((WDT->CTRL.reg & WDT_CTRL_ALWAYSON) == 0)
    {
    }

    wdt_get_config_defaults(&config_wdt);

    config_wdt.always_on   = false;
    config_wdt.enable      = true;
    config_wdt.clock_source   = GCLK_GENERATOR_0;
    config_wdt.timeout_period = WDT_PERIOD_16384CLK; // ~500mSn

    wdt_set_config(&config_wdt);

    wdt_reset_count();
}
/******************************************************************/
static void configure_extint(void)
{
    struct extint_chan_conf eint_chan_conf;
    extint_chan_get_config_defaults(&eint_chan_conf);

    eint_chan_conf.gpio_pin           = PIN_PA24A_EIC_EXTINT4;
    eint_chan_conf.gpio_pin_mux       = MUX_PA24A_EIC_EXTINT4;
    eint_chan_conf.gpio_pin_pull      = EXTINT_PULL_UP;
    eint_chan_conf.detection_criteria = EXTINT_DETECT_FALLING;
    eint_chan_conf.filter_input_signal = true;
    extint_chan_set_config(4, &eint_chan_conf);

    eint_chan_conf.gpio_pin           = PIN_PA09A_EIC_EXTINT7;
    eint_chan_conf.gpio_pin_mux       = MUX_PA09A_EIC_EXTINT7;
    eint_chan_conf.gpio_pin_pull      = EXTINT_PULL_UP;
    eint_chan_conf.detection_criteria = EXTINT_DETECT_FALLING;
    eint_chan_conf.filter_input_signal = true;
    extint_chan_set_config(7, &eint_chan_conf);

//    eint_chan_conf.gpio_pin           = PIN_PA08A_EIC_EXTINT6;
//    eint_chan_conf.gpio_pin_mux       = MUX_PA08A_EIC_EXTINT6;
//    eint_chan_conf.gpio_pin_pull      = EXTINT_PULL_NONE;
//    eint_chan_conf.detection_criteria = EXTINT_DETECT_FALLING;
//    eint_chan_conf.filter_input_signal = true;
//    extint_chan_set_config(6, &eint_chan_conf);

    extint_register_callback(extint_A_callback, 4, EXTINT_CALLBACK_TYPE_DETECT);
    extint_chan_enable_callback(4, EXTINT_CALLBACK_TYPE_DETECT);

    extint_register_callback(extint_B_callback, 7, EXTINT_CALLBACK_TYPE_DETECT);
    extint_chan_enable_callback(7, EXTINT_CALLBACK_TYPE_DETECT);

//    extint_register_callback(extint_HV_callback, 6, EXTINT_CALLBACK_TYPE_DETECT);
//    extint_chan_enable_callback(6, EXTINT_CALLBACK_TYPE_DETECT);

    NVIC_SetPriority(EIC_IRQn, SYSTEM_INTERRUPT_PRIORITY_LEVEL_0); // very high prio.
}
/******************************************************************/
static void configure_adc(void)
{
    adc_get_config_defaults(&conf_adc);
    conf_adc.accumulate_samples = ADC_AVGCTRL_SAMPLENUM_1024;
    //.divide_result = ADC_DIVIDE_RESULT_16;
    conf_adc.resolution  = ADC_RESOLUTION_CUSTOM;
    conf_adc.clock_source = GCLK_GENERATOR_0;
    conf_adc.reference = ADC_REFERENCE_INT1V;
    conf_adc.clock_prescaler = ADC_CLOCK_PRESCALER_DIV32;
    conf_adc.positive_input = ADC_POSITIVE_INPUT_PIN7;
    conf_adc.negative_input = ADC_NEGATIVE_INPUT_GND;
    adc_init(&adc_instance, ADC, &conf_adc);
    adc_enable(&adc_instance);

    adc_register_callback(&adc_instance, (adc_callback_t)adc_complete_callback, ADC_CALLBACK_READ_BUFFER);
    adc_enable_callback(&adc_instance, ADC_CALLBACK_READ_BUFFER);
    adc_read_buffer_job(&adc_instance, &raw_result, 1);
    NVIC_SetPriority(ADC_IRQn, SYSTEM_INTERRUPT_PRIORITY_LEVEL_1); // high prio.
}
/******************************************************************/
/******************************************************************/
/******************************************************************/
int main(void)
{
    //struct port_config pin;

    /*Configures  WDT driver*/
    configure_wdt();

    PIN_OUTPUT(PORT_PA25);
    PIN_HIGH(PORT_PA25);
    PIN_OUTPUT(PORT_PA23);
    PIN_HIGH(PORT_PA23);

    system_init();

    /*Initialize the delay driver*/
    delay_init();
    wdt_reset_count();
    delay_ms(400);

    /*Configures the External Interrupt*/
    configure_extint();

    /*Configures  TC driver*/
    configure_tc();

    /*Configures  TCC driver*/
    configure_tcc();

    /*Configures ADC*/
    configure_adc();

    /*Enable system interrupt*/
    system_interrupt_enable_global();

    /*Configures PORT for LED0*/
    uint8_t *ptr = 0x40000402; // RESET pin output
    *ptr |= 0x1;

    PIN_OUTPUT(PORT_PA08);

    SysTick_Config(system_gclk_gen_get_hz(GCLK_GENERATOR_0) / 1000);

    wdt_reset_count();
    delay_ms(400);

    /*Configure Modbus Lib */
    //Init_Modbus();

    eMB_AddReadWriteReg(&Adc_Buffer, 1, 8);
    eMB_AddReadWriteReg((void *)&Pulse_Width_A, 9, 1);
    eMB_AddReadWriteReg((void *)&Pulse_Width_B, 10, 1);
    eMB_AddReadWriteReg((void *)&Soft_StartA, 11, 1);
    eMB_AddReadWriteReg((void *)&Soft_StartB, 12, 1);
    eMB_AddReadWriteReg((void *)&Adc_Plate_A, 13, 1);
    eMB_AddReadWriteReg((void *)&Adc_Plate_B, 14, 1);
    eMB_AddReadWriteReg((void *)&FailCountA, 15, 1);
    eMB_AddReadWriteReg((void *)&FailCountB, 16, 1);
    eMB_AddReadWriteReg((void *)&Emc_Stop, 17, 1);
    eMB_AddReadWriteReg((void *)&HV_Dedect, 18, 1);
    eMB_AddReadWriteReg((void *)&Measure_PowerA, 19, 1);
    eMB_AddReadWriteReg((void *)&Measure_PowerB, 20, 1);
    eMB_AddReadWriteReg((void *)&Set_PowerA, 21, 1);
    eMB_AddReadWriteReg((void *)&Set_PowerB, 22, 1);
    eMB_AddReadWriteReg((void *)&Vin_Volt, 23, 1);
    eMB_AddReadWriteReg((void *)&Soft_StopA, 24, 1);
    eMB_AddReadWriteReg((void *)&Soft_StopB, 25, 1);
    eMB_AddReadWriteReg((void *)&PeriodA, 26, 1);
    eMB_AddReadWriteReg((void *)&PeriodB, 27, 1);
    eMB_AddReadWriteReg((void *)&PeriodStabilityA, 28, 1);
    eMB_AddReadWriteReg((void *)&PeriodStabilityB, 29, 1);

    Soft_StopA = 1;
    Soft_StartB = 1;
    Soft_StopB = 1;

    while(1)
    {
        //-----------------------
        if(Soft_StopA)
        {
            Soft_StopA = 0;
            PIN_HIGH(PORT_PA25);
            (PORT->Group[0]).PMUX[12].reg = 0x0; // pin periph. off PA24
            (PORT->Group[0]).PINCFG[25].reg = 0x0; // pin periph. off PA24
            tcc_stop_counter(&tcc_instance);
        }
        else if(Soft_StartA)
        {
            Soft_StartA = 0;
            PeriodStabilityA = 0;
            PeriodA = PWM_PERIOD_MAX;
            PI_Interger_Init(&PI_ChannelA);
            Pulse_Width_A = PWM_MIN_LIMIT;
            // peripheral açilirken pinin düsmemesi için gerekli islemler!
            tcc_set_compare_value(&tcc_instance, 1, 0);
            tcc_restart_counter(&tcc_instance);
            (PORT->Group[0]).PMUX[12].reg = 0x50; // pin periph. on PA25
            (PORT->Group[0]).PINCFG[25].reg = 0x01; // pin periph. on	PA25
            tcc_instance.hw->CC[1].reg = Pulse_Width_A;
            tcc_restart_counter(&tcc_instance);
        }
        //-----------------------
        tcc_instance.hw->CC[1].reg = Pulse_Width_A;
        tcc_instance.hw->CC[2].reg = (PeriodA - (PeriodA >> 2));
        tcc_instance.hw->PER.reg = PeriodA;
        //-----------------------
        if(Soft_StopB)
        {
            Soft_StopB = 0;
            Pulse_Width_B = 0;
//            PIN_HIGH(PORT_PA23);
//            (PORT->Group[0]).PMUX[11].reg = 0x0; // pin periph. off PA23
//            (PORT->Group[0]).PINCFG[23].reg = 0x0; // pin periph. off PA23
            //tc_stop_counter(&tc_instance);
            //tc_disable(&tc_instance);
            //tc_instance.hw->COUNT8.CTRLA.reg  &= ~TC_CTRLA_ENABLE; // tc disable
        }
        else if(Soft_StartB)
        {
            Soft_StartB = 0;
            PeriodStabilityB = 0;
            //PeriodB = PWM_PERIOD_MAX;
            PI_Interger_Init(&PI_ChannelB);
            Pulse_Width_B = PWM_MIN_LIMIT;
            // peripheral açilirken pinin düsmemesi için gerekli islemler!
//            tc_instance.hw->COUNT16.CC[1].reg = 0;
//            tc_start_counter(&tc_instance);
//						PIN_HIGH(PORT_PA23);
//            (PORT->Group[0]).PMUX[11].reg = 0x40; // pin periph. on PA23
//            (PORT->Group[0]).PINCFG[23].reg = 0x01; // pin periph. on	PA23
            //tc_instance.hw->COUNT16.CC[1].reg = Pulse_Width_B;
            //tc_start_counter(&tc_instance);
        }
        //-----------------------

        //-----------------------
        wdt_reset_count();
        Procces_Modbus();
        //-----------------------
        PIN_HIGH(PORT_PA08);
        PIN_LOW(PORT_PA08);
    }
}
/******************************************************************/
/******************************************************************/
/******************************************************************/
