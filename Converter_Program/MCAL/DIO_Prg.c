/**
 * @file    DIO_Prg.c
 * @brief   Digital I/O driver for ATmega32 (pin-based and port-based API)
 * @details Pins are numbered 0..31: PA0=0 ... PA7=7, PB0=8 ... PD7=31.
 *          port = pin/8, bit = pin%8.
 *          Pin modes come from DIO_PinsStatusArray (DIO_Cfg.c).
 * Author : mostafa_younis
 * Embedded Software Engineer
 */
#include "StdTypes.h"
#include "MemMap.h"
#include "DIO_Int.h"
#include "DIO_Priv.h"

/* Applies the mode table to all 32 pins. Call first in main(). */
void DIO_Init(void)
{
	DIO_Pin_t i;
	for(i=PINA0;i<TOTAL_PINS;i++)
	{
		DIO_InitPin(i,DIO_PinsStatusArray[i]);
	}
}


/* Configures one pin: direction (DDR) and PORT bit according to its status */

static void DIO_InitPin(DIO_Pin_t pin, DIO_PinStatus_t status)
{
	DIO_Port_t port=pin/8;      /* 0=A, 1=B, 2=C, 3=D (depends on the enum order) */
	u8 pin_num=pin%8;           /* bit number inside the port */
	
	switch(status)
	{
		case OUTPUT:            /* DDR=1, PORT=0 -> output, starts LOW */
		switch(port)
		{
			case PA:
			SET_BIT(DDRA,pin_num);
			CLR_BIT(PORTA,pin_num);
			break;
			case PB:
			SET_BIT(DDRB,pin_num);
			CLR_BIT(PORTB,pin_num);
			break;
			case PC:
			SET_BIT(DDRC,pin_num);
			CLR_BIT(PORTC,pin_num);
			break;
			case PD:
			SET_BIT(DDRD,pin_num);
			CLR_BIT(PORTD,pin_num);
			break;
		}
		break;
		case INFREE:            /* DDR=0, PORT=0 -> floating input (needs external pull) */
		switch(port)
		{
			case PA:
			CLR_BIT(DDRA,pin_num);
			CLR_BIT(PORTA,pin_num);
			break;
			case PB:
			CLR_BIT(DDRB,pin_num);
			CLR_BIT(PORTB,pin_num);
			break;
			case PC:
			CLR_BIT(DDRC,pin_num);
			CLR_BIT(PORTC,pin_num);
			break;
			case PD:
			CLR_BIT(DDRD,pin_num);
			CLR_BIT(PORTD,pin_num);
			break;
		}
		break;
		case INPULL:            /* DDR=0, PORT=1 -> input with internal pull-up */
		switch(port)
		{
			case PA:
			CLR_BIT(DDRA,pin_num);
			SET_BIT(PORTA,pin_num);
			break;
			case PB:
			CLR_BIT(DDRB,pin_num);
			SET_BIT(PORTB,pin_num);
			break;
			case PC:
			CLR_BIT(DDRC,pin_num);
			SET_BIT(PORTC,pin_num);
			break;
			case PD:
			CLR_BIT(DDRD,pin_num);
			SET_BIT(PORTD,pin_num);
			break;
		}
		break;
	}
	
}


/* Sets one pin HIGH or LOW by writing its PORT bit */
void DIO_WritePin(DIO_Pin_t pin,DIO_PinVoltage_t volt)
{
	DIO_Port_t port = pin/8;
	u8 pin_num=pin%8;
	if(volt==HIGH)
	{
		switch(port)
		{
			case PA:
			SET_BIT(PORTA,pin_num);
			break;
			case PB:
			SET_BIT(PORTB,pin_num);
			break;
			case PC:
			SET_BIT(PORTC,pin_num);
			break;
			case PD:
			SET_BIT(PORTD,pin_num);
			break;
		}
	}
	else
	{
		switch(port)
		{
			case PA:
			CLR_BIT(PORTA,pin_num);
			break;
			case PB:
			CLR_BIT(PORTB,pin_num);
			break;
			case PC:
			CLR_BIT(PORTC,pin_num);
			break;
			case PD:
			CLR_BIT(PORTD,pin_num);
			break;
		}
	}
}

/* Reads one pin from its PIN register (real voltage on the pin) */
DIO_PinVoltage_t DIO_ReadPin(DIO_Pin_t pin)
{
	DIO_Port_t port = pin/8;
	u8 pin_num=pin%8;
	DIO_PinVoltage_t volt = LOW;
	switch(port)
	{
		case PA:
		volt = READ_BIT(PINA,pin_num);
		break;
		case PB:
		volt = READ_BIT(PINB,pin_num);
		break;
		case PC:
		volt = READ_BIT(PINC,pin_num);
		break;
		case PD:
		volt = READ_BIT(PIND,pin_num);
		break;
	}
	return volt;
}


/* Writes all 8 bits of a PORT register at once */
void DIO_WritePort(DIO_Port_t port,u8 data)
{
	switch(port)
	{
		case PA:
		PORTA = data;
		break;
		case PB:
		PORTB = data;
		break;
		case PC:
		PORTC = data;
		break;
		case PD:
		PORTD = data;
		break;
	}
}


/* Reads all 8 pins of a port from its PIN register */
u8 DIO_ReadPort(DIO_Port_t port)
{
	u8 data=0;
	switch(port)
	{
		case PA:
		data = PINA;
		break;
		case PB:
		data = PINB;
		break;
		case PC:
		data = PINC;
		break;
		case PD:
		data = PIND;
		break;	
	}
	return data;
}



/* Inverts the PORT bit of one pin */
void DIO_TogglePin(DIO_Pin_t pin){
	
	DIO_Port_t port = pin/8;
	u8 pin_num=pin%8;
	switch(port)
	{
		case PA:
		TOG_BIT(PORTA,pin_num);
		break;
		case PB:
		TOG_BIT(PORTB,pin_num);
		break;
		case PC:
		TOG_BIT(PORTC,pin_num);
		break;
		case PD:
		TOG_BIT(PORTD,pin_num);
		break;
	}
	
	
	
}
