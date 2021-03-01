/*
 *  GTM Induction Driver
 *
 *  Created on: Feb 25, 2021
 *
 *  Author: Coskun ERGAN
 */

#include <asf.h>
#include "lib_modbus.h"

#define STRING_EOL    "\r"
#define STRING_HEADER "-- Getting Started Example --\r\n" \
		"-- "BOARD_NAME" --\r\n" \
		"-- Compiled: "__DATE__" "__TIME__" --\r\n" \
		"-- Pressing and release button SW0 should make LED0 on and off --"STRING_EOL


#ifdef __cplusplus
extern "C" {
#endif

void DelayUs(volatile uint32_t us);

static uint32_t count = 0;

static struct tc_module tc_instance;

#define TC_COUNT_VALUE 0//55535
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
static void extint_callback(void)
{
    update_led_state();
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
static void tc_callback_to_counter(
    struct tc_module *const module_inst)
{

    count ++;
    if(count % 800 == 0)
    {
        __NOP();
        //usart_serial_putchar(&cdc_uart_module, 'U');
        // usart_serial_write_packet(&cdc_uart_module, (uint8_t *)"The output is triggered by TC counter\r\n", 39);
        //printf("The output is triggered by TC counter\r\n");
    }

    tc_set_count_value(module_inst, TC_COUNT_VALUE);
}
/******************************************************************/
static void configure_tc(void)
{
    struct tc_config config_tc;

    tc_get_config_defaults(&config_tc);
    config_tc.counter_size    = TC_COUNTER_SIZE_16BIT;
    config_tc.counter_16_bit.value = TC_COUNT_VALUE;

    tc_init(&tc_instance, CONF_TC_INSTANCE, &config_tc);
    tc_enable(&tc_instance);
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
static void configure_modbus(void)
{
		Init_Modbus();
	
		eMB_AddReadWriteReg(&count, 1, 2);	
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

    /*Configures TC callback*/
    configure_tc_callbacks();

    /*Initialize the delay driver*/
    delay_init();

    /*Enable system interrupt*/
    system_interrupt_enable_global();

    /*Configures PORT for LED0*/
    port_get_config_defaults(&pin);
    pin.direction = PORT_PIN_DIR_OUTPUT;
    port_pin_set_config(LED0_PIN, &pin);

    port_pin_set_output_level(LED0_PIN, LED0_ACTIVE);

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
void DelayUs(volatile uint32_t us)
{
    //ms >>= 3;
    while(us--);
}
///**************************************/
//int main(void)
//{
//    system_init();
//    delay_init();

//    while(1)
//    {
//        /* Is button pressed? */
//        if(port_pin_get_input_level(BUTTON_0_PIN) == BUTTON_0_ACTIVE)
//        {
//            /* Yes, so turn LED on. */
//            port_pin_set_output_level(LED_0_PIN, LED_0_ACTIVE);
//            delay_ms(500);
//            port_pin_set_output_level(LED_0_PIN, !LED_0_ACTIVE);
//        }

//        DelayUs(100000);
//        port_pin_toggle_output_level(LED_0_PIN);
//    }
//}
