/**
 * @file    LCD_Int.h
 * @brief   16x2 character LCD (HD44780) driver interface, 4-bit mode
 * Author : mostafa_younis
 * Embedded Software Engineer
 */


#ifndef LCD_INT_H_
#define LCD_INT_H_

void LCD_Init(void);
void LCD_Clear(void);
void LCD_WriteChar(u8 ch);
void LCD_WriteString(char *str);
void LCD_WriteNumber(s32 num);
void LCD_WriteBinary(u8 num);
void LCD_WriteHex(u8 num);
void LCD_SetCursor(u8 line,u8 cell);
void LCD_CustomChar(u8 location,u8*pattern);
void StartRow2(void);
void StartRow1(void);




#endif /* LCD_INT_H_ */