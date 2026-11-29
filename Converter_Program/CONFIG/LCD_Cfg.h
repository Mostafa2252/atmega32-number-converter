/**
 * @file    LCD_Cfg.h
 * @brief   16x2 character LCD configuration (HD44780), 4-bit mode
 * @details RS = PA1, EN = PA2, D4..D7 = PA3..PA6. RW is tied to GND (write only).
 * Author : mostafa_younis
 * Embedded Software Engineer
 */


#ifndef LCD_CFG_H_
#define LCD_CFG_H_

#define  _4_bit  4
#define  _8_bit  8


#define LCD_MODE  _4_bit

#define RS  PINA1
#define EN  PINA2
#define LCD_PORT  PC


#define D7   PINA6
#define D6   PINA5
#define D5   PINA4
#define D4   PINA3


#endif /* LCD_CFG_H_ */