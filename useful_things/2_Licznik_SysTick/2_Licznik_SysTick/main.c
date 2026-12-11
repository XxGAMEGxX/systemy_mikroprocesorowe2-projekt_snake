/*-------------------------------------------------------------------------
					Technika Mikroprocesorowa 2 - laboratorium
					Lab 3 - Licznik SysTick
					autor: Mariusz Soko³owski
					wersja: 10.09.2024r.
----------------------------------------------------------------------------*/
	
#include "MKL05Z4.h"
#include "frdm_bsp.h"
#include "lcd1602.h"
#include "leds.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
volatile uint32_t czas=0;				// Licznik czasu, zliczaj¹cy sekundy od handlera
volatile uint8_t sekunda=0;			// Licznik przerwañ ( do 10)
volatile uint8_t sekunda_OK=0;		// "1"oznacza, ze handler od SysTick zliczy³ 10 przerwañ, ka¿de po 0.1s, czyli jedn¹ sekundê

void SysTick_Handler(void)	// Podprogram obs³ugi przerwania od SysTick'a
{ 
	sekunda+=1;				// Licz interwa³y równe 100ms
	if(sekunda==10)
	{
		sekunda=0;
		sekunda_OK=1;		// Daj znaæ, ¿e minê³a sekunda
	}
}


int main (void) 
{
	char display[]={0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20};
	
	LED_Init();									// Inicjalizacja diod LED
	LCD1602_Init();		 					// Inicjalizacja LCD
	LCD1602_Backlight(TRUE);  	// W³¹czenie podœwietlenia
	LCD1602_ClearAll();					// Wyczyœæ ekran
	LCD1602_Print("    We are");		// Wyœwietl powitanie (ci¹g tekstowy)
	LCD1602_SetCursor(0,1);			// Ustaw kursor na pocz¹tku drugiej linii
	LCD1602_Print("  the robots");	// Wyœwietl powitanie c.d.
	LCD1602_SetCursor(0,0);
	
	SysTick_Config(SystemCoreClock/10 );	// Start licznika SysTick ( przerwanie co 100ms)
	while(czas<3)		// Wyœwietlaj ekran powitalny przez 3 sekundy
	{
		if(sekunda_OK)
		{
			czas+=1;			// Licz sekundy
			sekunda_OK=0;
		}
	}
	czas=0;
	LCD1602_ClearAll();
	sprintf(display,"t=%02d",czas);	// Wyœwietl stan pocz¹tkowy licznika czasu
	LCD1602_Print(display);
	
  while(1)		// Pocz¹tek pêtli g³ównej
	{
		if(sekunda_OK)
		{
			czas+=1;
			if(czas==100)		// Licz sekundy do 100 (odmierz 100 sekund)
				czas=0;
			LCD1602_SetCursor(2,0);
			sprintf(display,"%02d",czas);	// Wyœwietl aktualny czas stopera
			LCD1602_Print(display);
			PTB->PTOR|=LED_R_MASK;	// W³¹cz czerwon¹ diodê LED na czas 1s lub wy³¹cz na czas 1s
			sekunda_OK=0;
		}
	}	
}
