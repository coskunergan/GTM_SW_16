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

static uint32_t count = 15;
static uint16_t raw_result;
static uint16_t Adc_Buffer[NUMBEROFADC];

static struct tc_module tc_instance;
static struct adc_module adc_instance;
static struct adc_config conf_adc;

#define TC_COUNT_VALUE 55535
/******************************************************************/
/******************************************************************/
/******************************************************************/
static void update_led_state(void)
{
    bool pin_state = port_pin_get_input_level(BUTTON_0_PIN);
    if(pin_state)
    {
        port_pin_set_output_level(LED_0_PIN, LED_0_INACTIVE);
    }
    else
    {
        port_pin_set_output_level(LED_0_PIN, LED_0_ACTIVE);
    }
}
/******************************************************************/
static void tc_callback_to_counter(struct tc_module *const module_inst)
{
		count++;
    if(count % 800 == 0)
    {
        __NOP();
    }
    //tc_set_count_value(module_inst, TC_COUNT_VALUE);
}
/******************************************************************/
static void extint_callback(void)
{
    //update_led_state();
}
/******************************************************************/
static void configure_eic_callback(void)
{
    extint_register_callback(extint_callback,
                             BUTTON_0_EIC_LINE,
                             EXTINT_CALLBACK_TYPE_DETECT);
    extint_chan_enable_callback(BUTTON_0_EIC_LINE,
                                EXTINT_CALLBACK_TYPE_DETECT);
}
/******************************************************************/
static void configure_tc_callbacks(void)
{
    tc_register_callback(
        &tc_instance,
        tc_callback_to_counter,
        TC_CALLBACK_OVERFLOW);
    tc_enable_callback(&tc_instance, TC_CALLBACK_OVERFLOW);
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
static void configure_adc_callbacks(void)
{
    adc_register_callback(&adc_instance, (adc_callback_t)adc_complete_callback, ADC_CALLBACK_READ_BUFFER);

    adc_enable_callback(&adc_instance, ADC_CALLBACK_READ_BUFFER);

    adc_read_buffer_job(&adc_instance, &raw_result, 1);
}
/******************************************************************/
/******************************************************************/
/******************************************************************/
static void configure_tc(void)
{
    struct tc_config config_tc;

    tc_get_config_defaults(&config_tc);
		config_tc.clock_prescaler            = TC_CLOCK_PRESCALER_DIV64;
    config_tc.counter_size    = TC_COUNTER_SIZE_16BIT;
    config_tc.counter_16_bit.value = TC_COUNT_VALUE;
    config_tc.wave_generation = TC_WAVE_GENERATION_NORMAL_PWM;
    config_tc.pwm_channel[0].enabled = true;
    config_tc.pwm_channel[0].pin_out = PIN_PA16F_TCC0_WO6;
    config_tc.pwm_channel[0].pin_mux = MUX_PA16E_TC1_WO0;//MUX_PA16F_TCC0_WO6//PINMUX_PA16E_TC1_WO0;
    tc_init(&tc_instance, CONF_TC_INSTANCE, &config_tc);
    tc_enable(&tc_instance);
		tc_set_compare_value(&tc_instance,0,32768);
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
    config_wdt.always_on      = false;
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

    eint_chan_conf.gpio_pin           = BUTTON_0_EIC_PIN;
    eint_chan_conf.gpio_pin_mux       = BUTTON_0_EIC_MUX;
    eint_chan_conf.detection_criteria = EXTINT_DETECT_FALLING;
    eint_chan_conf.filter_input_signal = true;
    extint_chan_set_config(BUTTON_0_EIC_LINE, &eint_chan_conf);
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

		eMB_AddReadWriteReg(&count, 1, 1);// TEST
    //eMB_AddReadWriteReg(&Adc_Buffer, 1, NUMBEROFADC);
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
    configure_modbus();

    /*Configures the External Interrupt*/
    configure_extint();

    /*Configures the External Interrupt callback*/
    configure_eic_callback();

    /*Configures  TC driver*/
    configure_tc();
    configure_tc_callbacks();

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

    while(1)
    {
        wdt_reset_count();
        Procces_Modbus();
    }
}
/******************************************************************/
/******************************************************************/
/******************************************************************/
