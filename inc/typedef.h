
#ifndef _TYPEDEF_H
#define _TYPEDEF_H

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

typedef enum
{
    RESET = 0,
    SET = !RESET
} FlagStatus_t;

#define PIN_INPUT(x)  	((PORT->Group[0]).DIRCLR.reg = x)
#define PIN_OUTPUT(x)  	((PORT->Group[0]).DIRSET.reg = x)

#define PIN_HIGH(x)  	((PORT->Group[0]).OUTSET.reg = x)
#define PIN_LOW(x)  	((PORT->Group[0]).OUTCLR.reg = x)
#define PIN_TOGGLE(x) ((PORT->Group[0]).OUTTGL.reg = x)
#define PIN_GET(x)  	(((PORT->Group[0]).IN.reg & x) == x)

#endif
