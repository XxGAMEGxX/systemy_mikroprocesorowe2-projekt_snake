
	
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
#define SCREEN_COLS 3
#define MAX_FRUIT 5
uint8_t y =0;
uint8_t move = 0;
/*
snake
		   up y=0
left x=0    right x=2   1 is 0
			down y=2

*/

void SysTick_Handler(void)	// Podprogram obs?ugi przerwania od SysTick'a
{ 
	move=1;
}

typedef struct {//snake struct
    uint8_t x;
    uint8_t y;
} Point;

uint8_t cell(uint8_t col, uint8_t row){ // row + col to one number
	return SCREEN_COLS*(row)+col;
}



void snake_step(Point snake[],uint8_t snake_len, uint8_t add,int8_t w,Point *snake_head)//if add = 0, step if add = 1 step+add 1
{
	for (int i = snake_len - 1-add; i > 0; i--) { // snake move
			snake[i] = snake[i - 1];
	}
	if(abs(w)>30)//w<0 left  /  w> right
	{
		if(snake_head->x != 1) 
		{
			snake_head->y = 1+((w > 0) - (w < 0))*(snake_head->x-1);
			snake_head->x = 1;
		}else{
			snake_head->x = 1+((w > 0) - (w < 0))*(snake_head->y-1)*(-1);
			snake_head->y = 1;
		}
	}
	snake[0].x += snake_head->x-1;
	snake[0].y += snake_head->y-1;
}

void disp_sweep(uint8_t screen[][8]){ // multiplexed custom charachter screen display for snake purpose 
	uint8_t count = 0;
	for(uint8_t col = 0; col<SCREEN_COLS; col++)
	{
		for(uint8_t row = 0; row<2; row++)
		{
			LCD1602_LoadCustomChar(count,(const char *)screen[cell(col,row)]);
			
			LCD1602_SetCursor(col,row);
			LCD1602_Write8(count,1);
			LCD1602_SetCursor((col+SCREEN_COLS-3)%SCREEN_COLS,(row+1)%2);
			//LCD1602_Write8(7,1);
		}
	}
}

void snake_to_screen(Point snake[],uint8_t snake_length,uint8_t screen[SCREEN_COLS*2][8])
{
	for(uint8_t i=0;i<8*SCREEN_COLS*2;i++)
	{
		screen[i/8][i%8] = 0x00;
	}
	for(uint8_t i=0;i<snake_length;i++)
	{
		screen[cell(snake[i].y/8,snake[i].x/5)][snake[i].y%8]|=1U>>snake[i].x%5;
	}
}

int main (void) 
{
	SysTick_Config(SystemCoreClock ); // break every 1s 
	
	srand(1234); // random seed (maybe do it with toutchpad first input)
	
	uint8_t screen[SCREEN_COLS*2][8];
	static const char full_block[8] = { //custom charahter for multiplexing
    0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F
	};
	Point snake[MAX_LENGTH]; //snake
	uint8_t snake_len = 3; // starting snake lenght
	Point snake_head;
	snake_head.x = 2;
	snake_head.y = 1;//headed right
	for(uint8_t i =0;i<snake_len;i++) //initialise snake start pos
	{
		snake[i].x = i;
		snake[i].y = 3;
	}
	//Point fruit[MAX_FRUIT];
	
	int8_t w=0;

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
	
	snake_to_screen(snake, snake_len, screen);
	disp_sweep(screen);
  while(1)		// start of main loop
	{

		w=TSI_ReadSlider();		// Odczytaj pozycjê panelu dotykowego
		if(move){
			//snake_step(snake, snake_len, 0,w,&snake_head);
			snake_to_screen(snake, snake_len, screen);
			
			move = 0;
		}
		disp_sweep(screen);
		LCD1602_SetCursor(8,0);
		LCD1602_PrintNum(w);
				

			
		
	}
}
