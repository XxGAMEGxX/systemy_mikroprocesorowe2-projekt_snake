
	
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
void disp_sweep(char *screen[]){
	uint8_t count = 0;
	for(uint8_t col = 0; col<SCREEN_COLS; col++)
	{
		for(uint8_t row = 0; row<2; row++)
		{
			LCD1602_LoadCustomChar(count,screen[cell(col,row)]);
			
			LCD1602_SetCursor(col,row);
			LCD1602_Write8(count,1);
			LCD1602_SetCursor((col+SCREEN_COLS-3)%SCREEN_COLS,(row+1)%2);
			LCD1602_Write8(7,1);
		}
	}
}

int main (void) 
{
	static const char full_block[8] = {
    0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F
	};
	Point snake[MAX_LENGTH];
	uint8_t snake_len = 3;
	for(uint8_t i =0;i<snake_len;i++)
	{
		snake[i].x = i;
		snake[i].y = 3;
	}
	
	uint8_t w=0;

	LCD1602_Init();		 					// LCD initialisation
	LCD1602_Backlight(TRUE);  	// turn on backlight
	TSI_Init();									// toutch panel initialisation

	LCD1602_ClearAll();					// clear screen

	
	LCD1602_LoadCustomChar(7,full_block); // load custom char for multiplexing
	
	LCD1602_SetCursor(0,0); 	// test screen
	LCD1602_Print("1234567890ABCDEF");
	LCD1602_SetCursor(0,1);		
	LCD1602_Write8(7,1);
	
	DELAY(10000);
	LCD1602_ClearAll();
	uint8_t count=0,row=0,col = 0;
	uint8_t x_bit=0,y_row=0;
  while(1)		// start of main loop
	{

		w=TSI_ReadSlider();		// Odczytaj pozycjê panelu dotykowego

				

			
		
	}
}
