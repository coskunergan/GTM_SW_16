/*
*  Modbus Library
*
*  Created on: Oct 30, 2019
*
*  Author: Coskun ERGAN
*/


#include <asf.h>
#include "lib_modbus.h"
#include "stdio_serial.h"
#include "conf_uart_serial.h"

#include "modbus\include\mb.h"
#include "modbus\include\mbport.h"

static uint8_t rx_byte;
static uint8_t rx_temp;
static uint8_t tx_byte;

static struct usart_module cdc_uart_module;

/*********************************************************/
static void usart_read_callback(const struct usart_module *const usart_module)
{
    uint8_t bTaskWoken = MB_FALSE;

		rx_temp = rx_byte;
	
    bTaskWoken = pxMBFrameCBByteReceived();
	
    usart_read_buffer_job(&cdc_uart_module, (uint8_t *)&rx_byte, 1);

    if(bTaskWoken == MB_TRUE)
    {
      // msg.data = eMODBUS_TASKWOKEN;
    }
}
/*********************************************************/
static void usart_write_callback(const struct usart_module *const usart_module)
{
    uint8_t bTaskWoken = MB_FALSE;

    bTaskWoken = pxMBFrameCBTransmitterEmpty();

    if(bTaskWoken == MB_TRUE)
    {
        //msg.data = eMODBUS_TASKWOKEN;
    }
}
/*********************************************************/
void Modbus_Hw_SendByte(uint8_t byte)
{
    tx_byte = byte;
    usart_write_buffer_job(&cdc_uart_module, (uint8_t *)&tx_byte, 1);
}
/*********************************************************/
uint8_t Modbus_Hw_GetByte(void)
{
    return rx_temp;
}
/*********************************************************/
void Modbus_Hw_Init(uint8_t port, uint32_t baudrate, uint8_t databit, uint8_t parity)
{
    struct usart_config usart_conf;

    if(port == 1)
    {
        usart_get_config_defaults(&usart_conf);
        switch(parity)
        {
            default:
            case MB_PAR_NONE:
                usart_conf.parity = USART_PARITY_NONE;
                break;
            case MB_PAR_ODD:
                usart_conf.parity = USART_PARITY_ODD;
                break;
            case MB_PAR_EVEN:
                usart_conf.parity = USART_PARITY_EVEN;
                break;
        }
        switch(databit)
        {
            case 7:
                usart_conf.character_size = USART_CHARACTER_SIZE_7BIT;
                usart_conf.stopbits = USART_STOPBITS_2;
                break;
            default:
            case 8:
                usart_conf.character_size = USART_CHARACTER_SIZE_8BIT;
                usart_conf.stopbits = USART_STOPBITS_1;
                break;
            case 9:
                usart_conf.character_size = USART_CHARACTER_SIZE_9BIT;
                usart_conf.stopbits = USART_STOPBITS_1;
                break;
        }
        usart_conf.mux_setting = CONF_STDIO_MUX_SETTING;
        usart_conf.pinmux_pad0 = CONF_STDIO_PINMUX_PAD0;
        usart_conf.pinmux_pad1 = CONF_STDIO_PINMUX_PAD1;
        usart_conf.pinmux_pad2 = CONF_STDIO_PINMUX_PAD2;
        usart_conf.pinmux_pad3 = CONF_STDIO_PINMUX_PAD3;
        usart_conf.baudrate    = baudrate;

        usart_serial_init(&cdc_uart_module, CONF_STDIO_USART_MODULE, &usart_conf);

        usart_enable(&cdc_uart_module);

        usart_register_callback(&cdc_uart_module, (usart_callback_t)usart_read_callback, USART_CALLBACK_BUFFER_RECEIVED);

        usart_enable_callback(&cdc_uart_module, USART_CALLBACK_BUFFER_RECEIVED);

        usart_read_buffer_job(&cdc_uart_module, (uint8_t *)&rx_byte, 1);

        usart_serial_write_packet(&cdc_uart_module, (uint8_t *)"\r\nRestart\r\n", 11);// TEST

        usart_register_callback(&cdc_uart_module, (usart_callback_t)usart_write_callback, USART_CALLBACK_BUFFER_TRANSMITTED);

        usart_enable_callback(&cdc_uart_module, USART_CALLBACK_BUFFER_TRANSMITTED);
				
				NVIC_SetPriority(SERCOM1_IRQn, SYSTEM_INTERRUPT_PRIORITY_LEVEL_3);	 // low prio.
    }
}
/*********************************************************/
void Modbus_Hw_DeInit()
{
    __NOP();
}
/*********************************************************/
void Modbus_Hw_Rx_State(uint8_t state)
{
    if(state == MB_TRUE)
    {
        //HAL_GPIO_WritePin(MB_UART_EN_PORT, MB_UART_EN_PIN, GPIO_PIN_RESET);// RX mode on
        usart_read_buffer_job(&cdc_uart_module, (uint8_t *)&rx_byte, 1);
    }
    else
    {
        usart_abort_job(&cdc_uart_module, USART_TRANSCEIVER_RX);
    }
}
/*********************************************************/
void Modbus_Hw_Tx_State(uint8_t state)
{
    if(state == MB_TRUE)
    {
        //     HAL_GPIO_WritePin(MB_UART_EN_PORT, MB_UART_EN_PIN, GPIO_PIN_SET);// TX mode on
        pxMBFrameCBTransmitterEmpty();
    }
    else
    {
        usart_abort_job(&cdc_uart_module, USART_TRANSCEIVER_TX);
    }
}
/*********************************************************/
void Modbus_Hw_Disable(void)
{
    __NOP();
}
/*********************************************************/
/*********************************************************/
/*********************************************************/

