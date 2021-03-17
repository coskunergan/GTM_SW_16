/*
 *  GTM Induction Driver
 *
 *  Created on: Feb 25, 2021
 *
 *  Author: Coskun ERGAN
 */

#include <asf.h>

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

#define PWM_WIDTH         600
#define PWM_START_DELAY   600
#define PWM_PERIOD        0xFFFF

#define TCC_CHANNEL_A          1
#define TC_CHANNEL_A           1
#define TCC_CAPTURE_CHANNEL_A  3

#define TCC_CHANNEL_B          0
#define TC_CHANNEL_B           0
#define TCC_CAPTURE_CHANNEL_B  2

#define count  Adc_Buffer[0]
static uint16_t raw_result;
static uint16_t Adc_Buffer[NUMBEROFADC];

static volatile uint8_t pulse_on_A = 0;
static volatile uint8_t pulse_on_B = 0;

static volatile uint32_t Capture_A;
static volatile uint32_t Capture_B;

static volatile uint32_t Start_A;
static volatile uint32_t Start_B;

static volatile uint32_t Pulse_Width_A = PWM_WIDTH;
static volatile uint32_t Pulse_Width_B = PWM_WIDTH;

static struct tc_module tc_instance;
static struct tcc_module tcc_instance;
static struct adc_module adc_instance;
static struct adc_config conf_adc;

#define PIN_HIGH(x)  	((PORT->Group[0]).OUTSET.reg = x)
#define PIN_LOW(x)  	((PORT->Group[0]).OUTCLR.reg = x)
#define PIN_TOGGLE(x)  	((PORT->Group[0]).OUTTGL.reg = x)
#define PIN_GET(x)  	(((PORT->Group[0]).IN.reg & x) == x)

/******************************************************************/
/******************************************************************/
/******************************************************************/
static void tc_chA_overflow(struct tc_module *const module_inst)
{
    PIN_HIGH(PORT_PA08);
    PIN_LOW(PORT_PA08);
    PIN_HIGH(PORT_PA08);
    PIN_LOW(PORT_PA08);
    tc_stop_counter(&tc_instance);
    //tc_set_count_value(&tc_instance, 0x7FFE);
    tc_set_compare_value(&tc_instance, 0, 2000);
}
/******************************************************************/
static void tcc_chB_overflow(struct tcc_module *const module_inst)
{
    PIN_HIGH(PORT_PA08);
    PIN_LOW(PORT_PA08);
    PIN_HIGH(PORT_PA08);
    PIN_LOW(PORT_PA08); 
    tcc_stop_counter(&tcc_instance);
    //tcc_set_compare_value(&tcc_instance, 1, 2000);
}
/******************************************************************/
void TCC0_Handler(void)
{
    // PIN_HIGH(PORT_PA08);
    // if(TCC0->INTFLAG.reg & TCC_INTFLAG_MC1)
    // {
    //     TCC0->INTFLAG.reg = TCC_INTFLAG_MC1;
    //     if(pulse_on_A == 1)
    //     {
    //         TCC0->WAVE.reg &= ~TCC_WAVE_POL(1 << TCC_CHANNEL_A);
    //         TCC0->CC[TCC_CHANNEL_A].reg = (Start_A + Pulse_Width_A) & PWM_PERIOD;
    //         pulse_on_A = 0;
    //     }
    //     else
    //     {
    //         TCC0->CC[TCC_CHANNEL_A].reg = PWM_PERIOD + 1;
    //         TCC0->WAVE.reg |= TCC_WAVE_POL(1 << TCC_CHANNEL_A); // ok
    //         (PORT->Group[0]).PINCFG[25].reg = 0; // pin periph. off
    //         PIN_LOW(PORT_PA25);
    //     }
    // }
    // else if(TCC0->INTFLAG.reg & TCC_INTFLAG_MC0)
    // {
    //     TCC0->INTFLAG.reg = TCC_INTFLAG_MC0;
    //     if(pulse_on_B == 1)
    //     {
    //         TCC0->WAVE.reg &= ~TCC_WAVE_POL(1 << TCC_CHANNEL_B);
    //         TCC0->CC[TCC_CHANNEL_B].reg = (Start_B + Pulse_Width_B) & PWM_PERIOD;
    //         pulse_on_B = 0;
    //     }
    //     else
    //     {
    //         TCC0->CC[TCC_CHANNEL_B].reg = PWM_PERIOD + 1;
    //         TCC0->WAVE.reg |= TCC_WAVE_POL(1 << TCC_CHANNEL_B); // ok
    //         //(PORT->Group[0]).PINCFG[8].reg = 0; // pin periph. off
    //         (PORT->Group[0]).PMUX[4].reg = 0; // pin periph. on
    //         (PORT->Group[0]).PMUX[12].reg = 0; // pin periph. on
    //         //PIN_LOW(PORT_PA08);
    //     }
    // }
    // PIN_LOW(PORT_PA08);
}
/******************************************************************/
void EIC_Handler(void)
{
    PIN_HIGH(PORT_PA08);

    if(EIC->INTFLAG.reg & (0x1 << 4))
    {
        EIC->INTFLAG.reg = (0x1 << 4);
        //     Start_A = TCC0->CC[TCC_CAPTURE_CHANNEL_A].reg;// dummy read mandatory.
        //     Start_A = ((uint32_t)TCC0->CC[TCC_CAPTURE_CHANNEL_A].reg + PWM_START_DELAY) & PWM_PERIOD;
        //     TCC0->CC[TCC_CHANNEL_A].reg = (uint32_t)Start_A;
        //     (PORT->Group[0]).PINCFG[25].reg = 1; // pin periph. on
        //     pulse_on_A = 1;
    }
    else if(EIC->INTFLAG.reg & (0x1 << 7))
    {
        EIC->INTFLAG.reg = (0x1 << 7);
        //     //(PORT->Group[0]).PINCFG[8].reg = 1; // pin periph. on
        //     (PORT->Group[0]).PMUX[4].reg = 0x5; // pin periph. on
        //     (PORT->Group[0]).PMUX[12].reg = 0x50; // pin periph. on
        //     Start_B = TCC0->CC[TCC_CAPTURE_CHANNEL_B].reg;// dummy read mandatory.
        //     Start_B = ((uint32_t)TCC0->CC[TCC_CAPTURE_CHANNEL_B].reg + PWM_START_DELAY) & PWM_PERIOD;
        //     TCC0->CC[TCC_CHANNEL_B].reg = (uint32_t)Start_B;
        //     pulse_on_B = 1;
    }
    PIN_LOW(PORT_PA08);
}
/******************************************************************/
static void extint_A_callback(void)
{
}
/******************************************************************/
static void extint_B_callback(void)
{
}
/******************************************************************/
static void adc_complete_callback(struct adc_module *const module)
{
    static ADC_List_t ADCs = ePNTC_ADC;
    Adc_Buffer[ADCs] = raw_result;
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
        adc_set_gain(&adc_instance, ADC_GAIN_FACTOR_16X);
    }
    else
    {
        adc_set_gain(&adc_instance, ADC_GAIN_FACTOR_1X);
    }
    adc_read_buffer_job(&adc_instance, &raw_result, 1);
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
    config_tcc.double_buffering_enabled  = false;
    config_tcc.compare.wave_polarity[0] = TCC_WAVE_POLARITY_0;
    config_tcc.compare.wave_polarity[1] = TCC_WAVE_POLARITY_0;
    config_tcc.compare.wave_polarity[2] = TCC_WAVE_POLARITY_0;
    config_tcc.compare.wave_polarity[3] = TCC_WAVE_POLARITY_0;
    config_tcc.counter.clock_prescaler = TCC_CLOCK_PRESCALER_DIV1;
    config_tcc.counter.period = PWM_PERIOD;
    config_tcc.compare.match[TCC_MATCH_CAPTURE_CHANNEL_0] = 0;
    config_tcc.compare.match[TCC_MATCH_CAPTURE_CHANNEL_1] = 0;
    config_tcc.compare.match[TCC_MATCH_CAPTURE_CHANNEL_2] = 0;
    config_tcc.compare.match[TCC_MATCH_CAPTURE_CHANNEL_3] = 0;
    config_tcc.compare.wave_generation = TCC_WAVE_GENERATION_SINGLE_SLOPE_PWM;
    config_tcc.compare.channel_function[TCC_MATCH_CAPTURE_CHANNEL_0] = TCC_CHANNEL_FUNCTION_COMPARE;
    config_tcc.pins.enable_wave_out_pin[TCC_MATCH_CAPTURE_CHANNEL_0] = false;
    config_tcc.compare.channel_function[TCC_MATCH_CAPTURE_CHANNEL_1] = TCC_CHANNEL_FUNCTION_COMPARE;
    config_tcc.pins.enable_wave_out_pin[TCC_MATCH_CAPTURE_CHANNEL_1] = true;
    // config_tcc.compare.channel_function[TCC_MATCH_CAPTURE_CHANNEL_2] = TCC_CHANNEL_FUNCTION_CAPTURE;
    // config_tcc.pins.enable_wave_out_pin[TCC_MATCH_CAPTURE_CHANNEL_2] = false;
    // config_tcc.compare.channel_function[TCC_MATCH_CAPTURE_CHANNEL_3] = TCC_CHANNEL_FUNCTION_CAPTURE;
    // config_tcc.pins.enable_wave_out_pin[TCC_MATCH_CAPTURE_CHANNEL_3] = false;

    // config_tcc.pins.wave_out_pin[0] = PIN_PA08F_TCC0_WO4;
    // config_tcc.pins.wave_out_pin_mux[0] = MUX_PA08F_TCC0_WO4;
    config_tcc.pins.wave_out_pin[1] = PIN_PA25F_TCC0_WO5;
    config_tcc.pins.wave_out_pin_mux[1] = MUX_PA25F_TCC0_WO5;

    tcc_init(&tcc_instance, TCC0, &config_tcc);

    tcc_set_compare_value(&tcc_instance, 1, 1500);

    tcc_register_callback(&tcc_instance, (tcc_callback_t *)tcc_chB_overflow, TCC_CALLBACK_OVERFLOW);
    tcc_enable_callback(&tcc_instance, TCC_CALLBACK_OVERFLOW);

	struct tcc_events tcc_events = {
       // .on_event_perform_channel_action[0] = true,
	   //.generate_event_on_counter_overflow = true,
       // .generate_event_on_channel[1] = false,
		.on_input_event_perform_action[0] = true,
		.input_config[0].modify_action = true,
		.input_config[0].action = TCC_EVENT_ACTION_RETRIGGER
	};
    tcc_enable_events(&tcc_instance, &tcc_events);

    /* Configure external interrupt module to be event generator */
    struct extint_events extint_event_conf;
    memset(&extint_event_conf, 0, sizeof(struct extint_events));
    extint_event_conf.generate_event_on_detect[4] = true;
    extint_enable_events(&extint_event_conf);

    /* Configure channel */
    struct events_config config;
    events_get_config_defaults(&config);

    struct events_resource event_res;

    memset(&event_res, 0, sizeof(struct events_resource));
    /* Configure channel */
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
    config_tc.wave_generation = TC_WAVE_GENERATION_NORMAL_PWM;
    config_tc.counter_size    = TC_COUNTER_SIZE_16BIT;
    config_tc.run_in_standby           = true;
    config_tc.waveform_invert_output   = TC_WAVEFORM_INVERT_OUTPUT_NONE;
    config_tc.pwm_channel[0].enabled   = true;
    config_tc.pwm_channel[0].pin_mux   = MUX_PA16E_TC1_WO0;
    config_tc.pwm_channel[0].pin_out   = PIN_PA16E_TC1_WO0;
    config_tc.count_direction          = TC_COUNT_DIRECTION_UP;
    config_tc.counter_16_bit.value     = 0;
    config_tc.counter_16_bit.compare_capture_channel[TC_COMPARE_CAPTURE_CHANNEL_0] = 1000;

    tc_init(&tc_instance, TC1, &config_tc);

    tc_register_callback(&tc_instance, tc_chA_overflow, TC_CALLBACK_OVERFLOW);
    tc_enable_callback(&tc_instance, TC_CALLBACK_OVERFLOW);

    /** Creates a new configuration structure for CCL_ALTTC event. */
    struct tc_events conf_tcev;

    /** Configure CCL_ALTTC event. */
    conf_tcev.event_action = TC_EVENT_ACTION_RETRIGGER;
    conf_tcev.generate_event_on_compare_channel[0] = false;
    conf_tcev.generate_event_on_compare_channel[1] = false;
    conf_tcev.generate_event_on_overflow           = true;
    conf_tcev.invert_event_input                   = false;
    conf_tcev.on_event_perform_action              = true;

    /** Enable CCL_ALTTC event. */
    tc_enable_events(&tc_instance, &conf_tcev);

    struct extint_events extint_event_conf;
    memset(&extint_event_conf, 0, sizeof(struct extint_events));
    extint_event_conf.generate_event_on_detect[7] = true;
    extint_enable_events(&extint_event_conf);

    /* Configure channel */
    struct events_config config;
    events_get_config_defaults(&config);

    struct events_resource event_res;

    /* Configure user */
    memset(&event_res, 0, sizeof(struct events_resource));

    events_get_config_defaults(&config);
    config.generator      = EVSYS_ID_GEN_EIC_EXTINT_7;  // sol P08 ex7
    config.edge_detect    = EVENTS_EDGE_DETECT_NONE;
    config.path           = EVENTS_PATH_ASYNCHRONOUS;
    events_allocate(&event_res, &config);

    events_attach_user(&event_res, EVSYS_ID_USER_TC1_EVU);


    tc_enable(&tc_instance);

    NVIC_SetPriority(TC1_IRQn, SYSTEM_INTERRUPT_PRIORITY_LEVEL_0); // very high prio.
}
/******************************************************************/
static void configure_wdt(void)
{
    struct wdt_conf config_wdt;

    /* Check if WDT is locked */
    if((WDT->CTRL.reg & WDT_CTRL_ALWAYSON) == 0)
    {
    }

    wdt_get_config_defaults(&config_wdt);

    /* Set the Watchdog configuration settings */
    config_wdt.always_on   = false;
    config_wdt.enable      = true;
    config_wdt.clock_source   = GCLK_GENERATOR_0;
    config_wdt.timeout_period = WDT_PERIOD_16384CLK; // ~500mSn

    /* Initialize and enable the Watchdog with the user settings */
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
    eint_chan_conf.filter_input_signal = false;
    extint_chan_set_config(4, &eint_chan_conf);

    eint_chan_conf.gpio_pin           = PIN_PA09A_EIC_EXTINT7;
    eint_chan_conf.gpio_pin_mux       = MUX_PA09A_EIC_EXTINT7;
    eint_chan_conf.gpio_pin_pull      = EXTINT_PULL_UP;
    eint_chan_conf.detection_criteria = EXTINT_DETECT_FALLING;
    eint_chan_conf.filter_input_signal = false;
    extint_chan_set_config(7, &eint_chan_conf);

    extint_register_callback(extint_A_callback, 4, EXTINT_CALLBACK_TYPE_DETECT);
    extint_chan_enable_callback(4, EXTINT_CALLBACK_TYPE_DETECT);

    extint_register_callback(extint_B_callback, 7, EXTINT_CALLBACK_TYPE_DETECT);
    extint_chan_enable_callback(7, EXTINT_CALLBACK_TYPE_DETECT);

    NVIC_SetPriority(EIC_IRQn, SYSTEM_INTERRUPT_PRIORITY_LEVEL_0); // very high prio.
}
/******************************************************************/
static void configure_adc(void)
{
    adc_get_config_defaults(&conf_adc);
    conf_adc.clock_source = GCLK_GENERATOR_0;
    conf_adc.reference = ADC_REFERENCE_INTVCC1;
    conf_adc.clock_prescaler = ADC_CLOCK_PRESCALER_DIV16;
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
    struct port_config pin;

    /*Configures  WDT driver*/
    configure_wdt();

    system_init();

    /*Configure Modbus Lib */
    Init_Modbus();

    /*Configures the External Interrupt*/
    configure_extint();

    /*Configures  TC driver*/
    configure_tc();

    /*Configures  TCC driver*/
    configure_tcc();

    /*Initialize the delay driver*/
    delay_init();

    /*Configures ADC*/
    //configure_adc();

    /*Enable system interrupt*/
    system_interrupt_enable_global();

    /*Configures PORT for LED0*/
    //uint32_t *ptr = 0x40000400; // RESET pin outpur
    //*ptr |= 0x10000;

    port_get_config_defaults(&pin);
    pin.direction = PORT_PIN_DIR_OUTPUT;
    port_pin_set_config(PIN_PA08, &pin);
//		port_pin_set_config(PIN_PA08, &pin);
//		port_pin_set_config(PIN_PA25, &pin);

//    port_pin_set_output_level(LED0_PIN, LED0_ACTIVE);
//    port_pin_set_output_level(LED0_PIN, LED0_INACTIVE);
//    port_pin_set_output_level(LED0_PIN, LED0_ACTIVE);
//    port_pin_set_output_level(LED0_PIN, LED0_INACTIVE);

//   for(int i = 0; i < 3; i++)
//   {
//       wdt_reset_count();
//       port_pin_toggle_output_level(LED0_PIN);
//       delay_ms(500);
//   }

//    for(int i = 0; i < 20; i++)
//    {
//        wdt_reset_count();
//        port_pin_toggle_output_level(LED0_PIN);
//        delay_ms(100);
//    }

    eMB_AddReadWriteReg(&Adc_Buffer, 1, 8);
    eMB_AddReadWriteReg((void *)&Start_A, 9, 1);
    eMB_AddReadWriteReg((void *)&Start_B, 10, 1);

    while(1)
    {
        //PIN_TOGGLE(PORT_PA16);
        wdt_reset_count();
        Procces_Modbus();
    }
}
/******************************************************************/
/******************************************************************/
/******************************************************************/
