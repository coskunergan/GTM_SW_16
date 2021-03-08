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

#define count  Adc_Buffer[0]
static uint16_t raw_result, counter;
static uint16_t Adc_Buffer[NUMBEROFADC];
static volatile bool phase_up = true;

static struct tc_module tc_instance;
static struct tcc_module tcc_instance;
static struct adc_module adc_instance;
static struct adc_config conf_adc;

#define TC_COUNT_VALUE 55535
/******************************************************************/
/******************************************************************/
/******************************************************************/
//static void update_led_state(void)
//{
//    bool pin_state = port_pin_get_input_level(BUTTON_0_PIN);
//    if(pin_state)
//    {
//        port_pin_set_output_level(LED_0_PIN, LED_0_INACTIVE);
//    }
//    else
//    {
//        port_pin_set_output_level(LED_0_PIN, LED_0_ACTIVE);
//    }
//}
/******************************************************************/
static void tc_callback_to_counter(struct tc_module *const module_inst)
{
    //tc_set_count_value(module_inst, TC_COUNT_VALUE);
}
/******************************************************************/
static void tcc_callback_to_ch2(struct tc_module *const module_inst)
{
    if(phase_up)
    {
        TCC0->WAVE.reg |= TCC_WAVE_POL(4);
        tcc_set_compare_value(&tcc_instance, 2, Adc_Buffer[1] + 5000);
    }
    else
    {
        TCC0->WAVE.reg &= ~TCC_WAVE_POL(4);
        tcc_set_compare_value(&tcc_instance, 2, Adc_Buffer[1] - 5000);
    }
}
/******************************************************************/
static void tcc_callback_to_ch3(struct tc_module *const module_inst)
{
    if(phase_up)
    {
        TCC0->WAVE.reg |= TCC_WAVE_POL(8);
        tcc_set_compare_value(&tcc_instance, 3, Adc_Buffer[2] + 5000);
    }
    else
    {
        TCC0->WAVE.reg &= ~TCC_WAVE_POL(8);
        tcc_set_compare_value(&tcc_instance, 3, Adc_Buffer[2] - 5000);
    }
}
/******************************************************************/
static void tcc_callback_to_overflow(struct tc_module *const module_inst)
{
    count += 100;
    phase_up = !phase_up;
}
/******************************************************************/
static void extint_0_callback(void)
{
    count++;
    Adc_Buffer[1] = tcc_get_capture_value(&tcc_instance, TCC_MATCH_CAPTURE_CHANNEL_1);

    if(phase_up)
    {
        if((uint32_t)Adc_Buffer[1] + 100 < 0xFFFF)
        {
            TCC0->WAVE.reg &= ~TCC_WAVE_POL(4);
            tcc_set_compare_value(&tcc_instance, 2, Adc_Buffer[1] + 100);
        }
        else
        {
            tcc_set_compare_value(&tcc_instance, 2, 0xFFFF - ((Adc_Buffer[1] + 100) - 0xFFFF));
        }
    }
    else
    {
        if(Adc_Buffer[1] > 100)
        {
            TCC0->WAVE.reg |= TCC_WAVE_POL(4);
            tcc_set_compare_value(&tcc_instance, 2, Adc_Buffer[1] - 100);
        }
        else
        {
            tcc_set_compare_value(&tcc_instance, 2, 100 - Adc_Buffer[1]);
        }
    }
}
/******************************************************************/
static void extint_1_callback(void)
{
    count++;
    Adc_Buffer[2] = tcc_get_capture_value(&tcc_instance, TCC_MATCH_CAPTURE_CHANNEL_0);

    if(phase_up)
    {
        TCC0->WAVE.reg &= ~TCC_WAVE_POL(8);
        tcc_set_compare_value(&tcc_instance, 3, Adc_Buffer[2] + 100);
    }
    else
    {
        TCC0->WAVE.reg |= TCC_WAVE_POL(8);
        tcc_set_compare_value(&tcc_instance, 3, Adc_Buffer[2] - 100);
    }
}
/******************************************************************/
static void configure_tc_callbacks(void)
{
//    tc_register_callback(
//        &tc_instance,
//        tc_callback_to_counter,
//        TC_CALLBACK_OVERFLOW);
//    tc_enable_callback(&tc_instance, TC_CALLBACK_OVERFLOW);
}
/******************************************************************/
static void adc_complete_callback(struct adc_module *const module)
{
//    static ADC_List_t ADCs = ePNTC_ADC;
//    Adc_Buffer[ADCs] = raw_result;
//    ADCs++;
//    ADCs %= NUMBEROFADC;
//    switch(ADCs)
//    {
//        case ePNTC_ADC:
//            adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN7);
//            break;
//        case eCURR1_ADC:
//            adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN2);
//            break;
//        case eVCE1_ADC:
//            adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN1);
//            break;
//        case eNTC1_ADC:
//            adc_set_positive_input(&adc_instance
//        case eVIN_ADC:
//            adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN6);
//            break;
//        case eCURR2_ADC:
//            adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN3);
//            break;
//        case eVCE2_ADC:
//            adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN4);
//            break;
//        case eNTC2_ADC:
//            adc_set_positive_input(&adc_instance, ADC_POSITIVE_INPUT_PIN5);
//            break;
//        default:
//            break;
//    }
//    if((ADCs == eCURR1_ADC) || (ADCs == eCURR2_ADC))
//    {
//        adc_set_gain(&adc_instance, ADC_GAIN_FACTOR_16X);
//    }
//    else
//    {
//        adc_set_gain(&adc_instance, ADC_GAIN_FACTOR_1X);
//    }
//    adc_read_buffer_job(&adc_instance, &raw_result, 1);
}
/******************************************************************/
static void configure_adc_callbacks(void)
{
    adc_register_callback(&adc_instance, (adc_callback_t)adc_complete_callback, ADC_CALLBACK_READ_BUFFER);

    adc_enable_callback(&adc_instance, ADC_CALLBACK_READ_BUFFER);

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
    config_tcc.double_buffering_enabled  = false;
    config_tcc.compare.wave_polarity[0] = TCC_WAVE_POLARITY_1;
    config_tcc.compare.wave_polarity[1] = TCC_WAVE_POLARITY_1;
    config_tcc.compare.wave_polarity[2] = TCC_WAVE_POLARITY_1;
    config_tcc.compare.wave_polarity[3] = TCC_WAVE_POLARITY_1;
    config_tcc.counter.clock_prescaler = TCC_CLOCK_PRESCALER_DIV1024;
    config_tcc.counter.period = 0xFFFF;
    config_tcc.compare.match[TCC_MATCH_CAPTURE_CHANNEL_0] = 0;
    config_tcc.compare.match[TCC_MATCH_CAPTURE_CHANNEL_1] = 0;
    config_tcc.compare.match[TCC_MATCH_CAPTURE_CHANNEL_2] = 0;
    config_tcc.compare.match[TCC_MATCH_CAPTURE_CHANNEL_3] = 0;
    config_tcc.compare.wave_generation = TCC_WAVE_GENERATION_DOUBLE_SLOPE_CRITICAL;
    config_tcc.compare.channel_function[TCC_MATCH_CAPTURE_CHANNEL_0] = TCC_CHANNEL_FUNCTION_CAPTURE;
    config_tcc.pins.enable_wave_out_pin[TCC_MATCH_CAPTURE_CHANNEL_0] = false;
    config_tcc.compare.channel_function[TCC_MATCH_CAPTURE_CHANNEL_1] = TCC_CHANNEL_FUNCTION_CAPTURE;
    config_tcc.pins.enable_wave_out_pin[TCC_MATCH_CAPTURE_CHANNEL_1] = false;
    //config_tcc.compare.channel_function[TCC_MATCH_CAPTURE_CHANNEL_2] = TCC_CHANNEL_FUNCTION_CAPTURE;
    config_tcc.pins.enable_wave_out_pin[TCC_MATCH_CAPTURE_CHANNEL_2] = true;
    //config_tcc.compare.channel_function[TCC_MATCH_CAPTURE_CHANNEL_3] = TCC_CHANNEL_FUNCTION_CAPTURE;
    config_tcc.pins.enable_wave_out_pin[TCC_MATCH_CAPTURE_CHANNEL_3] = true;

    config_tcc.pins.wave_out_pin[TCC_CHANNEL_NUM_2] = PIN_PA08E_TCC0_WO2;
    config_tcc.pins.wave_out_pin_mux[TCC_CHANNEL_NUM_2] = MUX_PA08E_TCC0_WO2;
    config_tcc.pins.wave_out_pin[TCC_CHANNEL_NUM_3] = PIN_PA25E_TCC0_WO3;
    config_tcc.pins.wave_out_pin_mux[TCC_CHANNEL_NUM_3] = MUX_PA25E_TCC0_WO3;
    tcc_init(&tcc_instance, TCC0, &config_tcc);

    tcc_register_callback(&tcc_instance, tcc_callback_to_overflow, TCC_CALLBACK_OVERFLOW);
    tcc_enable_callback(&tcc_instance, TCC_CALLBACK_OVERFLOW);
    tcc_register_callback(&tcc_instance, tcc_callback_to_ch2, TCC_CALLBACK_CHANNEL_2);
    tcc_enable_callback(&tcc_instance, TCC_CALLBACK_CHANNEL_2);
    tcc_register_callback(&tcc_instance, tcc_callback_to_ch3, TCC_CALLBACK_CHANNEL_3);
    tcc_enable_callback(&tcc_instance, TCC_CALLBACK_CHANNEL_3);

//    struct tcc_events tcc_events =
//    {
////				.on_event_perform_channel_action[0] = true,
////				.on_event_perform_channel_action[1] = true,
//        .on_input_event_perform_action[0] = true,
//				.on_input_event_perform_action[1] = true,
//        .input_config[0].modify_action = false,
//				.input_config[1].modify_action = false,
////        .generate_event_on_channel[0] = false,
////				.generate_event_on_channel[1] = false,
////        .output_config.modify_generation_selection = false,
//        .input_config[0].action = TCC_EVENT_ACTION_PERIOD_PULSE_WIDTH_CAPTURE,//TCC_EVENT_ACTION_PERIOD_PULSE_WIDTH_CAPTURE
//				.input_config[1].action = TCC_EVENT_ACTION_PERIOD_PULSE_WIDTH_CAPTURE//TCC_EVENT_ACTION_PERIOD_PULSE_WIDTH_CAPTURE
//    };


    struct tcc_events events;
    memset(&events, 0, sizeof(struct tcc_events));

    events.on_event_perform_channel_action[0] = true;
    events.on_event_perform_channel_action[1] = true;
    tcc_enable_events(&tcc_instance, &events);

    /* Configure external interrupt module to be event generator */
    struct extint_events extint_event_conf;
    memset(&extint_event_conf, 0, sizeof(struct extint_events));
    extint_event_conf.generate_event_on_detect[4] = true;
    extint_event_conf.generate_event_on_detect[7] = true;
    extint_enable_events(&extint_event_conf);

    /* Configure channel */
    struct events_config config;
    events_get_config_defaults(&config);

    struct events_resource event_res;

    memset(&event_res, 0, sizeof(struct events_resource));
    /* Configure channel */
    events_get_config_defaults(&config);
    config.generator      = EVSYS_ID_GEN_EIC_EXTINT_4;  // sag PA25 ex4
    config.edge_detect    = EVENTS_EDGE_DETECT_NONE;
    config.path           = EVENTS_PATH_ASYNCHRONOUS;
    events_allocate(&event_res, &config);

    /* Configure user */
    events_attach_user(&event_res, EVSYS_ID_USER_TCC0_MC_0);

    memset(&event_res, 0, sizeof(struct events_resource));

    events_get_config_defaults(&config);
    config.generator      = EVSYS_ID_GEN_EIC_EXTINT_7; // sol PA8 ex7
    config.edge_detect    = EVENTS_EDGE_DETECT_NONE;
    config.path           = EVENTS_PATH_ASYNCHRONOUS;
    events_allocate(&event_res, &config);

    events_attach_user(&event_res, EVSYS_ID_USER_TCC0_MC_1);

    tcc_enable(&tcc_instance);
//		tcc_set_compare_value(&tcc_instance, 0, 32768);
//		tcc_set_compare_value(&tcc_instance, 1, 35768);
//    tcc_set_compare_value(&tcc_instance, 2, 32768);
//    tcc_set_compare_value(&tcc_instance, 3, 35768);
}
/******************************************************************/
static void configure_tc(void)
{
//    struct tc_config config_tc;

//    tc_get_config_defaults(&config_tc);
//    config_tc.clock_prescaler = TC_CLOCK_PRESCALER_DIV64;
//    config_tc.counter_size    = TC_COUNTER_SIZE_16BIT;
//    config_tc.counter_16_bit.value = TC_COUNT_VALUE;
//    config_tc.wave_generation = TC_WAVE_GENERATION_NORMAL_PWM;
//    config_tc.pwm_channel[0].enabled = true;
//    config_tc.pwm_channel[0].pin_out = PIN_PA16F_TCC0_WO6;
//    config_tc.pwm_channel[0].pin_mux = MUX_PA16E_TC1_WO0;//MUX_PA16F_TCC0_WO6//PINMUX_PA16E_TC1_WO0;
//    tc_init(&tc_instance, TC1, &config_tc);
//    tc_enable(&tc_instance);
//    tc_set_compare_value(&tc_instance, 0, 32768);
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

    eint_chan_conf.gpio_pin           = PIN_PA09A_EIC_EXTINT7;
    eint_chan_conf.gpio_pin_mux       = MUX_PA09A_EIC_EXTINT7;
    eint_chan_conf.gpio_pin_pull       = EXTINT_PULL_UP;
    eint_chan_conf.detection_criteria = EXTINT_DETECT_FALLING;
    eint_chan_conf.filter_input_signal = true;
    extint_chan_set_config(7, &eint_chan_conf);

    eint_chan_conf.gpio_pin           = PIN_PA24A_EIC_EXTINT4;
    eint_chan_conf.gpio_pin_mux       = MUX_PA24A_EIC_EXTINT4;
    eint_chan_conf.gpio_pin_pull       = EXTINT_PULL_UP;
    eint_chan_conf.detection_criteria = EXTINT_DETECT_FALLING;
    eint_chan_conf.filter_input_signal = true;
    extint_chan_set_config(4, &eint_chan_conf);

    extint_register_callback(extint_0_callback, 7, EXTINT_CALLBACK_TYPE_DETECT);
    extint_chan_enable_callback(7, EXTINT_CALLBACK_TYPE_DETECT);

    extint_register_callback(extint_1_callback, 4, EXTINT_CALLBACK_TYPE_DETECT);
    extint_chan_enable_callback(4, EXTINT_CALLBACK_TYPE_DETECT);
}
/******************************************************************/
static void configure_modbus(void)
{
    Init_Modbus();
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

    eMB_AddReadWriteReg(&counter, 1, 1);
    eMB_AddReadWriteReg(&Adc_Buffer, 2, NUMBEROFADC);
}
/******************************************************************/
/******************************************************************/
/******************************************************************/
int main(void)
{
//    struct port_config pin;

    /*Configures  WDT driver*/
    configure_wdt();

    system_init();

    /*Configure Modbus Lib */
    configure_modbus();

    /*Configures the External Interrupt*/
    configure_extint();

    /*Configures  TC driver*/
    //configure_tc();
    //configure_tc_callbacks();

    /*Configures  TCC driver*/
    configure_tcc();

    /*Initialize the delay driver*/
    delay_init();

    /*Configures ADC*/
    configure_adc();
    configure_adc_callbacks();

    /*Enable system interrupt*/
    system_interrupt_enable_global();

    /*Configures PORT for LED0*/
//    port_get_config_defaults(&pin);
//    pin.direction = PORT_PIN_DIR_OUTPUT;
//    port_pin_set_config(LED0_PIN, &pin);

//    port_pin_set_output_level(LED0_PIN, LED0_ACTIVE);

//    for(int i = 0; i < 3; i++)
//    {
//        wdt_reset_count();
//        port_pin_toggle_output_level(LED0_PIN);
//        delay_ms(500);
//    }

//    for(int i = 0; i < 20; i++)
//    {
//        wdt_reset_count();
//        port_pin_toggle_output_level(LED0_PIN);
//        delay_ms(100);
//    }


    Adc_Buffer[1] = 1000;
    while(1)
    {
        counter = tcc_get_count_value(&tcc_instance);
        wdt_reset_count();
        Procces_Modbus();
    }
}
/******************************************************************/
/******************************************************************/
/******************************************************************/
