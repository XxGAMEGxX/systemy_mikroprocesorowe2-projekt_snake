
	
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
uint8_t y =0;
void LED_Init(void)
{
	SIM->SCGC5 |= SIM_SCGC5_PORTB_MASK;      // W³¹czenie portu B
	PORTB->PCR[8] |= PORT_PCR_MUX(1);
	PORTB->PCR[9] |= PORT_PCR_MUX(1);	
	PORTB->PCR[10] |= PORT_PCR_MUX(1);
	PTB->PDDR |= (1<<8)|(1<<9)|(1<<10);	// Ustaw na 1 bity 8, 9 i 10 – rola jako wyjœcia
	PTB->PDOR|= (1<<8)|(1<<9)|(1<<10);	// Zgaœ wszystkie diody
}


int main (void) 
{
	static const char full_block[8] = {
    0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F
	};
	LCD1602_LoadCustomChar(0,full_block);
	LCD1602_SetCursor(0,0);
					LCD1602_Print("1312312312312");
	uint8_t w=0;
	char display[]={0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20};	
	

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
	LCD1602_SetCursor(0,1);			// Wyœwietl stan pocz¹tkowy pola dotykowego
	LCD1602_Print("--");
	
  while(1)		// Pocz¹tek pêtli g³ównej
	{
		//=~y;
		w=TSI_ReadSlider();		// Odczytaj pozycjê panelu dotykowego
	
		
		

					LCD1602_SetCursor(0,0);
					LCD1602_Print("    ");
					//LCD1602_FillRow(0,0x00);
				
			
			
			
		
	}
}
