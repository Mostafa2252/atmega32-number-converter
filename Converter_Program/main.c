 
/**
 * @file    main.c
 * @brief   Number system converter (DEC / HEX / BIN) for ATmega32
 * @details Uses a 16x2 character LCD and a keypad. The user picks a
 *          conversion mode on the first screen, then enters a number
 *          and the result is shown on the LCD.
 * @target  ATmega32 @ 8 MHz
 * Author : mostafa_younis
 * Embedded Software Engineer
 */
#include "StdTypes.h"
#include "MemMap.h"
#include "DIO_Int.h"
#include "LCD_Int.h"
#include "KEYPAD_Int.h"
#include "NUMBER_MODE.h"
#define F_CPU  8000000
#include <util/delay.h>


int main(void)
{
	
	 /* ---- Initialization ---- */
	 DIO_Init();       /* Configure pin directions / pull-ups first */
	 LCD_Init();       /* LCD needs DIO ready before init */
	 KEYPAD_Init();
	 Converter_Init();           /* Converter module init (reset mode flag, etc.) */

	 /* ---- Main loop: run the screen of the currently selected mode ---- */
   
    while (1) 
    {
		if (converter_GetFlag() == No)       FirstScreen();   /* mode menu */
		if (converter_GetFlag() == DToB)     DecToBin();
		if (converter_GetFlag() == DToH)     DecToHex();
		if (converter_GetFlag() == HToB)     HexToBin();
		if (converter_GetFlag() == HToD)     HexToDec();
		if (converter_GetFlag() == BToD)     BinToDec();
		if (converter_GetFlag() == BToH)     BinToHex();
    }
}

