/**
 * @file    NUMBER_MODE.h
 * @brief   DEC / HEX / BIN converter application interface
 * Author : mostafa_younis
 * Embedded Software Engineer
 */
#ifndef NUMBER_MODE_H_
#define NUMBER_MODE_H_

/* Current mode of the converter: one conversion, or No = menu */
typedef enum{
	DToH,     /* DEC -> HEX */
	DToB,     /* DEC -> BIN */
	HToD,     /* HEX -> DEC */
	HToB,     /* HEX -> BIN */
	BToD,     /* BIN -> DEC */
	BToH,     /* BIN -> HEX */
	No        /* no conversion selected: show the menu */
}Operation_t;

/* Welcome screen. Call once after LCD_Init() and KEYPAD_Init() */
void Converter_Init(void);

/* Menu: asks for the source and target system and sets the mode */
void FirstScreen(void);

/* Conversion screens: run until '*' is pressed, then return to the menu */
void DecToHex(void);
void DecToBin(void);
void HexToDec(void);
void HexToBin(void);
void BinToDec(void);
void BinToHex(void);

/* Returns the current mode, used by main() to choose the screen */
Operation_t converter_GetFlag(void);

#endif /* NUMBER_MODE_H_ */