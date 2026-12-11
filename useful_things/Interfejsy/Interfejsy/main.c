/*-------------------------------------------------------------------------
					Technika Mikroprocesorowa 2 - laboratorium
					Lab 2 - Interfejsy u¿ytkownika
					autor: Mariusz Soko³owski
					wersja: 10.09.2024r.
----------------------------------------------------------------------------*/
	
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

void LED_Init(void)
{
	SIM->SCGC5 |= SIM_SCGC5_PORTB_MASK;      // W³¹czenie portu B
	PORTB->PCR[8] |= PORT_PCR_MUX(1);
	PORTB->PCR[9] |= PORT_PCR_MUX(1);	
	PORTB->PCR[10] |= PORT_PCR_MUX(1);
	PTB->PDDR |= (1<<8)|(1<<9)|(1<<10);	// Ustaw na 1 bity 8, 9 i 10 – rola jako wyjœcia
	PTB->PDOR|= (1<<8)|(1<<9)|(1<<10);	// Zgaœ wszystkie diody
}

void Klaw_Init(void)
{
	SIM->SCGC5 |= SIM_SCGC5_PORTA_MASK;		// W³¹czenie portu A
	PORTA->PCR[9] |= PORT_PCR_MUX(1);
	PORTA->PCR[10] |= PORT_PCR_MUX(1);
	PORTA->PCR[11] |= PORT_PCR_MUX(1);
	PORTA->PCR[12] |= PORT_PCR_MUX(1);
	PORTA->PCR[9] |= PORT_PCR_PE_MASK | PORT_PCR_PS_MASK;
	PORTA->PCR[10] |= PORT_PCR_PE_MASK | PORT_PCR_PS_MASK;
	PORTA->PCR[11] |= PORT_PCR_PE_MASK | PORT_PCR_PS_MASK;
	PORTA->PCR[12] |= PORT_PCR_PE_MASK | PORT_PCR_PS_MASK;
}


int main (void) 
{
	uint8_t w=0;
	char display[]={0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20};	
	
	Klaw_Init();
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
	LCD1602_SetCursor(0,0);			// Wyœwietl stan pocz¹tkowy pola dotykowego
	LCD1602_Print("--");
  while(1)		// Pocz¹tek pêtli g³ównej
	{
		w=TSI_ReadSlider();		// Odczytaj pozycjê panelu dotykowego
		if(w!=0)							// Wyœwietl pozycjê (w procentach) palca, je¿eli dotkniêto pola
		{
			LCD1602_SetCursor(0,0);
			sprintf(display,"%02d%%",w);
			LCD1602_Print(display);
		}
		if(!(PTA->PDIR&S2_MASK))	// Czy klawisz S2 wciœniêty?
		{
			DELAY(100)						// OpóŸnienie na drgania zestyków klawiatury
			if(!(PTA->PDIR&S2_MASK))	// Czy klawisz S2 wciœniêty?
			{
				PTB->PTOR|=LED_R;				// Jeœli tak, to zmieñ na stan przeciwny œwiecenie diody czerwonej
				DELAY(5000)						
			}
		}
	}
}
