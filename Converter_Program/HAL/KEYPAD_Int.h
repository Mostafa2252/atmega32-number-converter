/**
 * @file    KEYPAD_Int.h
 * @brief   4x4 keypad driver interface (matrix scan using DIO)
 * Author : mostafa_younis
 * Embedded Software Engineer
 */

#ifndef KEYPAD_INT_H_
#define KEYPAD_INT_H_

#include "KEYPAD_Cfg.h"


/**
 * @brief  Prepares the keypad pins.
 * @note   Sets all row pins HIGH (idle state). Call after DIO_Init().
 */
void KEYPAD_Init(void);

/**
 * @brief  Scans the keypad once.
 * @return The character of the pressed key from KeysArray,
 *         or NO_KEY if no key is pressed.
 */

u8 KEYPAD_GetKey(void);


#endif /* KEYPAD_INT_H_ */