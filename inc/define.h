
/*
 *  Define Pin Map Headers
 *
 *  Created on: Feb 25, 2021
 *
 *  Author: Coskun ERGAN
 */
//--------------------------
#define SOFTWARE_VERSION  10
#define HARDWARE_VERSION  10
//--------------------------
#define PIN_INPUT(pin)  	(((port_group_registers_t *)PORT_BASE_ADDRESS)->PORT_DIRCLR = pin)
#define PIN_OUTPUT(pin)  	(((port_group_registers_t *)PORT_BASE_ADDRESS)->PORT_DIRSET = pin)

#define PIN_HIGH(pin)  		(((port_group_registers_t *)PORT_BASE_ADDRESS)->PORT_OUTSET = pin)
#define PIN_LOW(pin)  		(((port_group_registers_t *)PORT_BASE_ADDRESS)->PORT_OUTCLR = pin)
#define PIN_TOGGLE(pin)  	(((port_group_registers_t *)PORT_BASE_ADDRESS)->PORT_OUTTGL = pin)
#define PIN_GET(pin)  	  ((((port_group_registers_t *)PORT_BASE_ADDRESS)->PORT_IN & pin) == pin)
//--------------------------
#define WDT_CLEAR()    		(((wdt_registers_t *)WDT_BASE_ADDRESS)->WDT_CLEAR = WDT_CLEAR_CLEAR(WDT_CLEAR_CLEAR_KEY_Val))
#define WDT_INIT()  			\
		 if((((wdt_registers_t *)WDT_BASE_ADDRESS)->WDT_CTRL  & WDT_CTRL_ALWAYSON(1))==0) \
		 { \
			WDT_CLEAR(); \
			((wdt_registers_t *)WDT_BASE_ADDRESS)->WDT_CONFIG = WDT_CONFIG_PER(WDT_CONFIG_PER_16K_Val);  \
			((wdt_registers_t *)WDT_BASE_ADDRESS)->WDT_CTRL = WDT_CTRL_ENABLE(1) | WDT_CTRL_ALWAYSON(1); \
		 } \
//--------------------------
#define RESET_PIN_ASSIGNED_IO()    (((pm_registers_t *)PM_BASE_ADDRESS)->PM_EXTCTRL = PM_EXTCTRL_SETDIS(1))
//--------------------------
		 
//-------------------------- 
#define ENB_PIN  			PORT_PA28
#define TX_PIN  			PORT_PA30
#define RX_PIN  			PORT_PA31
#define FB1_INT_PIN  	PORT_PA24
#define PWM1_PIN  		PORT_PA25
#define NTC1_ADC_PIN  PORT_PA02
#define VCE1_ADC_PIN  PORT_PA03
#define CURR1_ADC_PIN PORT_PA04
#define CURR2_ADC_PIN PORT_PA05
#define VCE2_ADC_PIN  PORT_PA06
#define NTC2_ADC_PIN  PORT_PA07
#define PWM2_PIN  		PORT_PA08
#define FB2_INT_PIN  	PORT_PA09
#define VIN_ADC_PIN  	PORT_PA14
#define PNTC_ADC_PIN  PORT_PA15
#define HV_INT_PIN  	PORT_PA16
#define SEL1_PIN  		PORT_PA22
#define SEL2_PIN  		PORT_PA23
//--------------------------

