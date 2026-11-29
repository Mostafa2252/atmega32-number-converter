/**
 * @file    KEYPAD_Cfg.h
 * @brief   4x4 keypad configuration
 * @details Rows    : PB4..PB7 (outputs, idle HIGH, scanned one at a time)
 *          Columns : PD2..PD5 (inputs with internal pull-up, active LOW)
 *          The pins must be contiguous because the driver uses
 *          FIRST_x + index.
 * Author : mostafa_younis
 * Embedded Software Engineer
 *			
 */


#ifndef KEYPAD_CFG_H_
#define KEYPAD_CFG_H_


#define ROW  4
#define COL  4

#define FIRST_OUTPUT  PINB4     /* first row pin    */
#define FIRST_INPUT   PIND2		/* first column pin */

#define NO_KEY  't'             /* returned when nothing is pressed */

#ifdef KEYPAD_PROG
								/* the keypad buttons configuration*/
u8 KeysArray[ROW][COL]={
	{'7','8','9','/'},
	{'4','5','6','*'},
	{'1','2','3','-'},
	{'c','0','=','+'}
};
#endif
#endif /* KEYPAD_CFG_H_ */