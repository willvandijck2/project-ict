// Basiscode voor het starten van eender welk project op een Nucleo-F091RC met Nucleo Extension Shield V2.
//
// OPM:
//	- via 'Project -> Manage -> Select software packs' kies je bij Keil::STM32F0xx_DFP voor versie 2.0.0.
//	- via 'Options for Target -> C/C++' zet je de compiler op C11, optimizations op O0 en warnings op AC5-like.
// 
// Versie: 20260129

// Includes.
#include "stm32f091xc.h"
#include "stdio.h"
#include "stdbool.h"
#include "leds.h"
#include "buttons.h"
#include "usart2.h"
#include "ad.h"
#include "main.h"
#include "oled.h"
#include "i2c1.h"

// Variabelen aanmaken. 
// OPM: het keyword 'static', zorgt ervoor dat de variabele enkel binnen dit bestand gebruikt kan worden.
static uint8_t count = 0;
static uint16_t sec = 100;
static uint8_t level = 1; 
static uint8_t lives = 3; 
static uint8_t points = 0; 
static bool isPressed = false;
static volatile uint32_t ticks = 0;
char buffer[40] = {};
void MakePoints(void)
{
	char levelcount[100];
	char pointcount[100];

	snprintf(levelcount, sizeof(levelcount), "level: %d   lives: %d", level, lives);
	snprintf(pointcount, sizeof(pointcount), "   points: %d", points);
	OLED_SetColumnStartAddress(0);

	OLED_StringToPage("|      | | | |      |",2,false);
	OLED_SetColumnStartAddress(0);
	OLED_StringToPage("|  -1  |1|5|1|  -1  |",3,false);
	OLED_SetColumnStartAddress(0);
	OLED_StringToPage("---------------------",4,false);
	OLED_SetColumnStartAddress(0);
	OLED_StringToPage(levelcount,6,false);
	OLED_StringToPage(pointcount,5,false);


}
void pressed(int position)
{
	if (position < 3 || position > 5)
	{
		for(int i = 0; i < 3; i++)
		{
		WaitForMs(300);
		lives -= 1;
		MakePoints();
		WaitForMs(300);
		lives += 1;
		MakePoints();
		}
		WaitForMs(300);
		lives -= 1;
		MakePoints();
		sprintf(buffer, "%d \r\n", points);
		StringToUsart2( buffer);
	}
	else if (position == 3 || position == 5)
	{
		for(int i = 0; i < 3; i++)
		{
		WaitForMs(300);
		points += 1;
		MakePoints();
		WaitForMs(300);
		points -= 1;
		MakePoints();
		}
		WaitForMs(300);
		points += 1;
		MakePoints();
		level += 1;
		sprintf(buffer, "%d \r\n", points);
		StringToUsart2( buffer);
	}
	else if (position == 4)
	{
		for(int i = 0; i < 4; i++)
		{
			OLED_FillScreen(1);
			OLED_FillScreen(0x00);
			WaitForMs(300);
		}

		for(int i = 0; i < 3; i++)
		{
		WaitForMs(300);
		points += 5;
		MakePoints();
		WaitForMs(300);
		points -= 5;
		MakePoints();
			
		}
		WaitForMs(300);
		points += 5;
		MakePoints();
		
		if (lives < 3)
		{
		for(int i = 0; i < 3; i++)
		{
		WaitForMs(300);
		lives += 1;
		MakePoints();
		WaitForMs(300);
		lives -= 1;
		MakePoints();
		}
		WaitForMs(300);
		lives += 1;
		
		}
		MakePoints();
		level += 1;
		sprintf(buffer, "%d \r\n", points);
		StringToUsart2( buffer);
	}
	OLED_FillScreen(0x00);

	
}
void Game_Over(void)
{
		char levelcount[100];
		char pointcount[100];
		snprintf(levelcount, sizeof(levelcount), "level: %d", level);
		snprintf(pointcount, sizeof(pointcount), "points: %d", points);
		OLED_FillScreen(0x00);
		OLED_SetColumnStartAddress(0);

		OLED_StringToPage(levelcount,2,false);
		OLED_SetColumnStartAddress(0);

		OLED_StringToPage(pointcount,3,false);
	OLED_SetColumnStartAddress(0);

		OLED_StringToPage("       game over       ",0,false);
		OLED_SetColumnStartAddress(0);

		OLED_StringToPage("press button 2         ",5,false);
		OLED_SetColumnStartAddress(0);

		OLED_StringToPage("to try again           ",6,false);
		while (!SW2Active())
		{
		}
		OLED_FillScreen(0x00);

		lives = 3;
		points = 0;
		level = 1;

}
// Entry point.
int main(void)
{
	// Initialisaties.
	SystemClock_Config();
	InitButtons();
	InitLeds();
	InitUsart2(9600);
	InitAd();
	InitI2C1();
	OLED_Init();
	// Laten weten dat we opgestart zijn, via de USART2 (USB).
	StringToUsart2("Reboot\r\n");
	
	// LED's testen.
	for(count = 0; count <= 8; count++)
	{
		SetLed(count);
		WaitForMs(100);
	}
	WaitForMs(250);
	ByteToLeds(0);
	OLED_FillScreen(0x00);
	char block[] = {"*"};
	

	// Oneindige lus starten.
	while (1)
	{	
		if (lives == 0)
		{
			Game_Over();
		}
		isPressed = false;
		sec = 100 /(1+(0.15*level));
		OLED_FillPage(0x00, 2);
		MakePoints();
		
		for (int i = 1; i < 9; i++)
		{
			if (isPressed == false)
			{
				WaitForMs(sec);
				
				OLED_SetColumnStartAddress(8 +(i-1)*13);
				OLED_StringToPage("  ", 1, false);				
				OLED_SetColumnStartAddress(8 +i*13);

				OLED_StringToPage(block, 1, false);
				if (SW1Active())
				{
					pressed(i);
					isPressed = true;
				}
			}
		}
		
		for (int i = 7; i >= 0; i--)
		{
			if (isPressed == false)
			{

				WaitForMs(sec);
				OLED_SetColumnStartAddress(8 +(i+1)*13);
				OLED_StringToPage("  ", 1, false);
				OLED_SetColumnStartAddress(8 + i*13);

				OLED_StringToPage(block, 1, false);
				if (SW1Active())
				{
					pressed(i);
					isPressed = true;
				}
			}
		}
	}
	
	// Terugkeren zonder fouten... (unreachable).
	return 0;
}

// Handler die iedere 1ms afloopt. Ingesteld met SystemCoreClockUpdate() en SysTick_Config().
void SysTick_Handler(void)
{
	ticks++;
}

// Wachtfunctie via de SysTick.
void WaitForMs(uint32_t timespan)
{
	uint32_t startTime = ticks;
	
	while(ticks < startTime + timespan);
}

// Klokken instellen. Deze functie niet wijzigen, tenzij je goed weet wat je doet.
void SystemClock_Config(void)
{
	RCC->CR |= RCC_CR_HSITRIM_4;														// HSITRIM op 16 zetten, dit is standaard (ook na reset).
	RCC->CR  |= RCC_CR_HSION;																// Internal high speed oscillator enable (8MHz)
	while((RCC->CR & RCC_CR_HSIRDY) == 0);									// Wacht tot HSI zeker ingeschakeld is
	
	RCC->CFGR &= ~RCC_CFGR_SW;															// System clock op HSI zetten (SWS is status geupdatet door hardware)	
	while((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_HSI);	// Wachten to effectief HSI in actie is getreden
	
	RCC->CR &= ~RCC_CR_PLLON;																// Eerst PLL uitschakelen
	while((RCC->CR & RCC_CR_PLLRDY) != 0);									// Wacht tot PLL zeker uitgeschakeld is
	
	RCC->CFGR |= RCC_CFGR_PLLSRC_HSI_PREDIV;								// 01: HSI/PREDIV selected as PLL input clock
	RCC->CFGR2 |= RCC_CFGR2_PREDIV_DIV2;										// prediv = /2		=> 4MHz
	RCC->CFGR |= RCC_CFGR_PLLMUL12;													// PLL multiplied by 12 => 48MHz
	
	FLASH->ACR |= FLASH_ACR_LATENCY;												//  meer dan 24 MHz, dus latency op 1 (p 67)
	
	RCC->CR |= RCC_CR_PLLON;																// PLL inschakelen
	while((RCC->CR & RCC_CR_PLLRDY) == 0);									// Wacht tot PLL zeker ingeschakeld is

	RCC->CFGR |= RCC_CFGR_SW_PLL; 													// PLLCLK selecteren als SYSCLK (48MHz)
	while((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);	// Wait until the PLL is switched on
		
	RCC->CFGR |= RCC_CFGR_HPRE_DIV1;												// SYSCLK niet meer delen, dus HCLK = 48MHz
	RCC->CFGR |= RCC_CFGR_PPRE_DIV1;												// HCLK niet meer delen, dus PCLK = 48MHz	
	
	SystemCoreClockUpdate();																// Nieuwe waarde van de core frequentie opslaan in SystemCoreClock variabele
	SysTick_Config(48000);																	// Interrupt genereren. Zie core_cm0.h, om na ieder 1ms een interrupt 
																													// te hebben op SysTick_Handler()
}
