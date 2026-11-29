/**
 * @file    DIO_Int.h
 * @brief   Digital I/O driver interface for ATmega32
 * @details Pin number = port*8 + bit, so PINA0=0 ... PIND7=31.
 *          The driver computes port = pin/8 and bit = pin%8,
 *          so the ORDER of the enums below must not change.
 * Author : mostafa_younis
 * Embedded Software Engineer
 */
#ifndef DIO_INT_H_
#define DIO_INT_H_


/* Pin mode, used in the DIO_PinsStatusArray table (DIO_Cfg.c) */
typedef enum{
	OUTPUT,
	INFREE,
	INPULL
}DIO_PinStatus_t;

/* Port index: must be 0..3 in this order (used by pin/8) */
typedef enum{
	PA,
	PB,
	PC,
	PD
}DIO_Port_t;

/* Logic level of a pin */
typedef enum{
	LOW,        /* 0 */
	HIGH        /* 1 */
}DIO_PinVoltage_t;

/* Pin number: 0..31, TOTAL_PINS = 32 is only a counter, not a real pin */
typedef enum{
	PINA0=0,
	PINA1=1,
	PINA2,
	PINA3,
	PINA4,
	PINA5,
	PINA6,
	PINA7,
	PINB0,
	PINB1,
	PINB2,
	PINB3,
	PINB4,
	PINB5,
	PINB6,
	PINB7,
	PINC0,
	PINC1,
	PINC2,
	PINC3,
	PINC4,
	PINC5,
	PINC6,
	PINC7,
	PIND0,
	PIND1,
	PIND2,
	PIND3,
	PIND4,
	PIND5,
	PIND6,
	PIND7,
	TOTAL_PINS
}DIO_Pin_t;

/** @brief Applies DIO_PinsStatusArray to all pins. Call first in main(). */
void DIO_Init(void);

/** @brief Sets a pin HIGH or LOW. Use on OUTPUT pins only. */
void DIO_WritePin(DIO_Pin_t pin,DIO_PinVoltage_t volt);

/** @brief Reads the real level of a pin (LOW or HIGH). */
DIO_PinVoltage_t DIO_ReadPin(DIO_Pin_t pin);

/** @brief Inverts the output level of a pin. Use on OUTPUT pins only. */
void DIO_TogglePin(DIO_Pin_t pin);

/** @brief Writes all 8 bits of a port. Also overwrites pull-ups of input pins. */
void DIO_WritePort(DIO_Port_t port,u8 data);

/** @brief Reads all 8 pins of a port. */
u8 DIO_ReadPort(DIO_Port_t port);
#endif /* DIO_INT_H_ */