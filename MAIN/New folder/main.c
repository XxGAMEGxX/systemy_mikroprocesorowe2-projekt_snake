
	
#include "MKL05Z4.h"
#include "frdm_bsp.h"
#include "lcd1602.h"
#include "tsi.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define S1_MASK	(1<<9)		// Maska dla klawisza S1
#define S2_MASK	(1<<10)		// Maska dla klawisza S2
#define LED_R		(1<<8)		// Maska dla diody czerwonej (R)
#define MAX_LENGTH 32   //max snake length
#define SCREEN_COLS 14
uint8_t y =0;

typedef struct {//snake struct
    int8_t x;
    int8_t y;
} Point;

uint8_t cell(uint8_t col, uint8_t row){
	return SCREEN_COLS*row+col;
}
void disp_sweep(char screen[][], uint_){
	for(uint8_t i = 0; i<SCREEN_COLS; i++)
		{
			
			//tmp[col] |= 0x1F;
			
			LCD1602_LoadCustomChar(count,tmp);
			
			LCD1602_SetCursor(i,0);
			LCD1602_Write8(count,1);
			LCD1602_SetCursor((i+7)%14,0);
			LCD1602_Write8(7,1);
}


int main (void) 
{
	static const char full_block[8] = {
    0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F
	};
	Point snake[]
	uint8_t snake_len = 3;
	for(uint8_t i =0;i<snake_len;i++)
	{
		snake[i].x = i;
		snake[i].y = 3;
	}
	
	uint8_t w=0;
	char display[]={0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20};	
	char display2[]={0x20,0x00,0x00,0x00,0x00,0x00,0x00,0x00};
	char tmp[]={0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};

	LED_Init();
	LCD1602_Init();		 					// Inicjalizacja LCD
	LCD1602_Backlight(TRUE);  	// W³¹czenie podœwietlenia
	TSI_Init();									// Inicjalizacja panelu dotykowego

	LCD1602_ClearAll();					// Wyczyœæ ekran
	LCD1602_Print("    Witam i");		// Wyœwietl powitanie (ci¹g tekstowy)
	LCD1602_SetCursor(0,1);			// Ustaw kursor na pocz¹tku drugiej linii
	LCD1602_Print("o zdrowie pytam.");	// Wyœwietl powitanie c.d.
	
	while(PTA->PDIR&S1_MASK);  	// Czy klawisz S1 wciœniêty? (oczekiwanie na wciœniêcie klawisza)
	
	LCD1602_ClearAll();
	
	LCD1602_LoadCustomChar(7,full_block);
	LCD1602_SetCursor(0,0);
	LCD1602_Print("1234567890ABCDEF");
	LCD1602_SetCursor(0,1);			// Wyœwietl stan pocz¹tkowy pola dotykowego
	LCD1602_Print("--");
	//LCD1602_Print_hex(0x00);
	LCD1602_Write8(7,1);
	DELAY(10000);
	LCD1602_ClearAll();
	uint8_t count=0,row=0,col = 0;
	uint8_t x_bit=0,y_row=0;
  while(1)		// Pocz¹tek pêtli g³ównej
	{
		//=~y;
		//w=TSI_ReadSlider();		// Odczytaj pozycjê panelu dotykowego
		//LCD1602_SetCursor(0,0);
		//uint8_t c = 0x00;
		//LCD1602_Print_hex(c);
	//memcpy(tmp, display2,sizeof(display2));
			//tmp[col] |= 0x20;
			

		
		for(uint8_t i = 0; i<14; i++)
		{

			
			memcpy(tmp, display2,sizeof(display2));
			if(i%2==0){
				tmp[col/2] |= 0x1C;
			} else {
				tmp[col/2] |= 0x03;
			}
			
			//tmp[col] |= 0x1F;
			
			LCD1602_LoadCustomChar(count,tmp);
			
			LCD1602_SetCursor(i,0);
			LCD1602_Write8(count,1);
			LCD1602_SetCursor((i+7)%14,0);
			LCD1602_Write8(7,1);
			col++;
			col=col%14;
			count++;
			count = count%7;
			//DELAY(10000);
		}
				
		/*for(uint8_t i = 0; i<16; i++)
		{
			//LCD1602_SetCursor(i,0);
			//LCD1602_PrintNum(count);
			//DELAY(100);
			

			
			memcpy(tmp, display2,sizeof(display2));
			tmp[col] |= 1U<<row;
			
			LCD1602_LoadCustomChar(count,tmp);
			
			LCD1602_SetCursor(0,0);
			LCD1602_Write8(count,1);
			row++;
			if(row>4) col++;
			row=row%5;
			col=col%10;
			count++;
			count = count%8;
			DELAY(10000);
		}*/
		/*for (uint8_t i = 0; i < 16; i++)
		{
			memcpy(tmp, display2, sizeof(display2));

			// y_row: 0..7 (wiersz znaku), x_bit: 0..4 (piksel w wierszu 5-bitowym)
			tmp[y_row] |= (1U << (4 - x_bit));

			LCD1602_LoadCustomChar(count, tmp);
			LCD1602_SetCursor(0, 0);          // ustaw kursor PO zaladowaniu CGRAM
			LCD1602_Write8(count, 1);         // wypisz znak z aktualnego slotu count

			x_bit++;
			if (x_bit >= 5) {
				x_bit = 0;
				y_row = (y_row + 1) % 8;
			}
			count = (count + 1) % 8;

			DELAY(10000)
		}		*/
			
			
			
		
	}
}
