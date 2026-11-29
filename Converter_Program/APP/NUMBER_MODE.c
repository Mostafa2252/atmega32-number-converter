/**
 * @file    NUMBER_MODE.c
 * @brief   Application layer of the DEC / HEX / BIN converter (8-bit values, 0..255)
 * @details Menu 1: choose the source system   1=DEC  2=HEX  3=BIN
 *          Menu 2: choose the target system   (key 1 or 2, as shown on the LCD)
 *
 *          Keys inside a conversion screen:
 *            0..9   digit (only 0 and 1 in BIN mode)
 *            +      HEX input: cycles the letter A..F at the cursor
 *            -      HEX input: confirms the letter shown by '+'
 *            =      convert
 *            c      clear
 *            *      back to the first menu
 * Author : mostafa_younis
 * Embedded Software Engineer
 */

#include "StdTypes.h"
#include "KEYPAD_Int.h"
#include "LCD_Int.h"
#include "NUMBER_MODE.h"
#define F_CPU    8000000
#include <util/delay.h>

Operation_t flag_converter=No;     /* current mode, read by main() through converter_GetFlag() */


static const u8 HEX[16]={'0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F'};

/* Waits until a key is pressed and returns it */
u8 CheckKey(void){
	u8 key = NO_KEY;
	while(key==NO_KEY)
	{
		key=KEYPAD_GetKey();
	}
	return key;
}

Operation_t converter_GetFlag(void)
{
	return flag_converter;
}


/* Welcome screen */
void Converter_Init(void)
{
	u8  j=5,f=2;
	u8 str[]="WELCOME";
	u8 str2[]="CONVERT PROGRAM";
	for(u8 i=0;str[i]!='\0';i++)
	{
		LCD_SetCursor(1,j);
		LCD_WriteChar(str[i]);
		j++;
		_delay_ms(100);
	}
	for(u8 i=0;str2[i]!='\0';i++)
	{
		LCD_SetCursor(2,f);
		LCD_WriteChar(str2[i]);
		f++;
		_delay_ms(100);
	}
	_delay_ms(500);
	
}


/* Menu: source system, then target system. Sets flag_converter */
void FirstScreen(void)
{
	u8 key=NO_KEY;
	
	LCD_Clear();
	u8 j=1;
	u8 str[]="CONVERT FROM";
	LCD_SetCursor(1,1);
	for(u8 i=0;str[i]!='\0';i++)
	{
		LCD_SetCursor(1,j);
		LCD_WriteChar(str[i]);
		_delay_ms(100);
		j++;
	}
	LCD_SetCursor(2,1);
	LCD_WriteString("DEC - HEX - BIN");
	
	
	key = CheckKey();
	if(key=='1')
	{
		LCD_Clear();
		LCD_SetCursor(1,1);
		LCD_WriteString("CONVERT TO ");
		LCD_SetCursor(2,1);
		LCD_WriteString("HEX - BIN");
		key = CheckKey();
		if(key == '1')
		{
			flag_converter = DToH;
			LCD_Clear();
		}
		else if(key == '2')
		{
			flag_converter =DToB;
			LCD_Clear();
		}
		else
		{
			key=CheckKey();
		}
	}
	
	else if(key=='2')
	{
		LCD_Clear();
		LCD_SetCursor(1,1);
		LCD_WriteString("CONVERT TO ");
		LCD_SetCursor(2,1);
		LCD_WriteString("DEC - BIN");
		key = CheckKey();
		if(key == '1')
		{
			flag_converter = HToD;
			LCD_Clear();
		}
		else if(key == '2')
		{
			flag_converter =HToB;
			LCD_Clear();
		}
		else
		{
			key=CheckKey();
		}
	}
	else if(key=='3')
	{
		LCD_Clear();
		LCD_SetCursor(1,1);
		LCD_WriteString("CONVERT TO ");
		LCD_SetCursor(2,1);
		LCD_WriteString("DEC - HEX");
		key =CheckKey();
		if(key == '1')
		{
			flag_converter = BToD;
			LCD_Clear();
		}
		else if(key == '2')
		{
			flag_converter =BToH;
			LCD_Clear();
		}
		else
		{
			key=CheckKey();
		}
	}
}



/* DEC -> HEX */
void DecToHex(void)
{
	u8 num=0,done=0,key = NO_KEY;
	
	LCD_SetCursor(1,1);
	LCD_WriteString("DEC:");
	LCD_SetCursor(2,1);
	LCD_WriteString("HEX:");
	LCD_SetCursor(1,5);
	
	while(1)
	{
		key = KEYPAD_GetKey();
		if(key == '*')
		{
			flag_converter = No;
			break;
		}
		if (key >='0' && key <='9')
		{
			if(done)
			{
				LCD_SetCursor(1,5);
				LCD_WriteString("            ");
				LCD_SetCursor(2,5);
				LCD_WriteString("              ");
				LCD_SetCursor(1,5);
				num = 0;
				done =0;
			}
			if(num*10 + (key-'0') <= 255)      /* ignore a digit that would pass 255 */
			{
				LCD_WriteChar(key);
				num = (num*10) + (key-'0');
			}
		}
		if(key == 'c' )
		{
			LCD_SetCursor(1,5);
			LCD_WriteString("            ");
			LCD_SetCursor(2,5);
			LCD_WriteString("              ");
			LCD_SetCursor(1,5);
			num = 0;
			done =0;
		}
		if(key == '=')
		{
			LCD_SetCursor(2,5);
			LCD_WriteHex(num);
			done = 1;
		}
		
		
	}
	

}





/* DEC -> BIN */
void DecToBin(void){
	u8 num=0,done =0,key=NO_KEY;
	
	LCD_SetCursor(1,1);
	LCD_WriteString("DEC:");
	LCD_SetCursor(2,1);
	LCD_WriteString("BIN:");
	LCD_SetCursor(1,5);
	
	while(1)
	{
		key = KEYPAD_GetKey();
		if(key>='0'&&key<='9')
		{
			if(done)
			{
				LCD_SetCursor(1,5);
				LCD_WriteString("            ");
				LCD_SetCursor(2,5);
				LCD_WriteString("              ");
				LCD_SetCursor(1,5);
				num = 0;
				done =0;
			}
			if(num*10 + (key-'0') <= 255)      /* ignore a digit that would pass 255 */
			{
				LCD_WriteChar(key);
				num = (num*10) + (key-'0');
			}
		}
		if(key == 'c')
		{
			LCD_SetCursor(1,5);
			LCD_WriteString("            ");
			LCD_SetCursor(2,5);
			LCD_WriteString("              ");
			LCD_SetCursor(1,5);
			num = 0;
			done =0;
		}
		if(key == '*')
		{
			flag_converter=No;
			break;
		}
		if(key == '=')
		{
			LCD_SetCursor(2,5);
			LCD_WriteBinary(num);
			done=1;
		}
	}
	
}





/* HEX -> DEC: up to 2 hex digits, letters with '+' (cycle) and '-' (confirm) */
void HexToDec(void)
{
	u8 key = NO_KEY,num=0,done=0,stor[2]={0},i=0,j=10,shown=0;
	
	LCD_SetCursor(1,1);
	LCD_WriteString("HEX:");
	LCD_SetCursor(2,1);
	LCD_WriteString("DEC:");
	LCD_SetCursor(1,5);
	
	while(1)
	{
		key = KEYPAD_GetKey();
		
		
		
		if(i<2 || done)
		{
			if(key>='0'&&key<='9')
			{
				if(done)
				{
					LCD_SetCursor(1,5);
					LCD_WriteString("            ");
					LCD_SetCursor(2,5);
					LCD_WriteString("              ");
					LCD_SetCursor(1,5);
					done = 0;
					i=0;
					stor[0]=0;
					stor[1]=0;
				}
				LCD_SetCursor(1,5+i);
				LCD_WriteChar(key);
				stor[i]=key - '0';
				i++;
				j=10;
				shown=0;
				
			}
			else if(key=='+')
			{
				if(done)
				{
					LCD_SetCursor(1,5);
					LCD_WriteString("            ");
					LCD_SetCursor(2,5);
					LCD_WriteString("              ");
					LCD_SetCursor(1,5);
					done = 0;
					i=0;
					stor[0]=stor[1]=0;
				}
				
				if(j==16)
				{
					j=10;
				}
				LCD_SetCursor(1,5+i);
				LCD_WriteChar(HEX[j]);
				j++;
				shown=1;
			}
			if(key=='-'&& done==0 && shown==1)
			{
				
				stor[i]= j-1;
				i++;
				LCD_SetCursor(1,5+i);
				j=10;
				shown=0;
			}
		}
		
		
		
		if(key=='c'){
			LCD_SetCursor(1,5);
			LCD_WriteString("      ");
			LCD_SetCursor(2,5);
			LCD_WriteString("        ");
			stor[0]=0;
			stor[1]=0;
			i=0;
			j=10;
			shown=0;
			done=0;
			LCD_SetCursor(1,5);
			key = NO_KEY;
		}
		if(key == '*')
		{
			flag_converter=No;
			break;
		}
		if(key == '=')
		{
			if(i==1)
			{
				num = stor[0];
			}
			else
			{
				num = (stor[0]<<4) | stor[1];
			}
			
			LCD_SetCursor(2,5);
			LCD_WriteNumber(num);
			done = 1;
		}
	}
	
	
}





/* HEX -> BIN: same input method as HexToDec */
void HexToBin(void)
{
	u8 key = NO_KEY,num=0,done=0,stor[2]={0},i=0,j=10,shown=0;
	
	LCD_SetCursor(1,1);
	LCD_WriteString("HEX:");
	LCD_SetCursor(2,1);
	LCD_WriteString("BIN:");
	LCD_SetCursor(1,5);
	
	while(1)
	{
		key = KEYPAD_GetKey();
		
		
		
		if(i<2 || done)
		{
			if(key>='0'&&key<='9')
			{
				if(done)
				{
					LCD_SetCursor(1,5);
					LCD_WriteString("            ");
					LCD_SetCursor(2,5);
					LCD_WriteString("              ");
					LCD_SetCursor(1,5);
					done = 0;
					i=0;
					stor[0]=0;
					stor[1]=0;
				}
				LCD_SetCursor(1,5+i);
				LCD_WriteChar(key);
				stor[i]=key - '0';
				i++;
				j=10;
				shown=0;
				
			}
			else if(key=='+')
			{
				if(done)
				{
					LCD_SetCursor(1,5);
					LCD_WriteString("            ");
					LCD_SetCursor(2,5);
					LCD_WriteString("              ");
					LCD_SetCursor(1,5);
					done = 0;
					i=0;
					stor[0]=stor[1]=0;
				}
				if(j==16)
				{
					j=10;
				}
				LCD_SetCursor(1,5+i);
				LCD_WriteChar(HEX[j]);
				j++;
				shown=1;
			}
			if(key=='-'&& done==0 && shown==1)
			{
				
				stor[i]= j-1;
				i++;
				LCD_SetCursor(1,5+i);
				j=10;
				shown=0;
			}
		}
		
		
		
		if(key=='c'){
			LCD_SetCursor(1,5);
			LCD_WriteString("      ");
			LCD_SetCursor(2,5);
			LCD_WriteString("        ");
			stor[0]=0;
			stor[1]=0;
			i=0;
			j=10;
			shown=0;
			done=0;
			LCD_SetCursor(1,5);
			key = NO_KEY;
		}
		if(key == '*')
		{
			flag_converter=No;
			break;
		}
		if(key == '=')
		{
			if(i==1)
			{
				num = stor[0];
			}
			else
			{
				num = (stor[0]<<4) | stor[1];
			}
			
			LCD_SetCursor(2,5);
			LCD_WriteBinary(num);
			done = 1;
		}
	}
}




/* BIN -> DEC: up to 8 bits, first bit typed is the MSB */
void BinToDec(void)
{
	u8 stor[8]={0},i=0,done=0,key = NO_KEY,num=0;
	
	LCD_SetCursor(1,1);
	LCD_WriteString("BIN:");
	LCD_SetCursor(2,1);
	LCD_WriteString("DEC:");
	LCD_SetCursor(1,5);
	while(1)
	{
		key = KEYPAD_GetKey();
		if(key=='0'||key =='1')
		{
			
			if(done)
			{
				LCD_SetCursor(1,5);
				LCD_WriteString("                   ");
				LCD_SetCursor(2,5);
				LCD_WriteString("                   ");
				LCD_SetCursor(1,5);
				for(u8 j=0;j<8;j++)
				{
					stor[j]=0;
				}
				done=0;
				i=0;
				num=0;
			}
			
			LCD_WriteChar(key);
			stor[i]=key -'0';
			i++;
			if(i==8)
			{
				done=1;
			}
		}
		
		
		if(key == 'c')
		{
			LCD_SetCursor(1,5);
			LCD_WriteString("                     ");
			LCD_SetCursor(2,5);
			LCD_WriteString("                     ");
			for(u8 j=0;j<8;j++)
			{
				stor[j]=0;
			}
			i=0;
			num =0;
			LCD_SetCursor(1,5);
		}
		
		
		if(key == '*')
		{
			flag_converter=No;
			break;
		}
		
		
		if(key == '=')
		{
			num = 0;
			for(u8 j=0;j<i;j++)
			{
				num = (num<<1) | stor[j];
			}
			LCD_SetCursor(2,5);
			LCD_WriteNumber(num);
			done = 1;
		}
	}
	
}






/* BIN -> HEX: same input method as BinToDec */
void BinToHex(void)
{
	u8 stor[8]={0},i=0,done=0,key = NO_KEY,num=0;

	LCD_SetCursor(1,1);
	LCD_WriteString("BIN:");
	LCD_SetCursor(2,1);
	LCD_WriteString("HEX:");
	LCD_SetCursor(1,5);
	while(1)
	{
		key = KEYPAD_GetKey();
		if(key=='0'||key =='1')
		{
			if(done)
			{
				LCD_SetCursor(1,5);
				LCD_WriteString("                   ");
				LCD_SetCursor(2,5);
				LCD_WriteString("                   ");
				LCD_SetCursor(1,5);
				for(u8 j=0;j<8;j++)
				{
					stor[j]=0;
				}
				done=0;
				i=0;
				num=0;
			}
			LCD_WriteChar(key);
			stor[i]=key -'0';
			i++;
			if(i==8)
			{
				done=1;
			}
			
		}
		if(key == 'c')
		{
			LCD_SetCursor(1,5);
			LCD_WriteString("                     ");
			LCD_SetCursor(2,5);
			LCD_WriteString("                     ");
			for(u8 j=0;j<8;j++)
			{
				stor[j]=0;
			}
			i=0;
			num=0;
			LCD_SetCursor(1,5);
		}
		if(key == '*')
		{
			flag_converter=No;
			break;
		}
		
		if(key == '=')
		{
			num = 0;
			for(u8 j=0;j<i;j++)
			{
				num = (num<<1) | stor[j];
			}
			LCD_SetCursor(2,5);
			LCD_WriteHex(num);
			done = 1;
		}
		
	}
	
}