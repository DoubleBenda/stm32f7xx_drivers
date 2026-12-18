/*
 * 006_SPI_master_communication_to_F303.c
 *
 *  Created on: 17 dic 2026
 *      Author: drbg
 */

#include "stm32f746xx.h"
#include <string.h>

/* Utilizziamo la periferica SPI2
 * *
 * 	PI0  : 	SPI2_NSS	-> Connessione su Board CN4 - 6
 * 	PI1 : 	SPI2_SCK	-> Connessione su Board CN7 - 7
 * 	PB14 : 	SPI2_MISO	-> Connessione su Board CN7 - 5
 *	PB15 : 	SPI2_MOSI	-> Connessione su Board CN7 - 4
 *
 *	ALT Function Mode : 5
 *
 *	Questa non è l'unica possibile configurazione, si potrebbero usare anche altri pin.
 *	ho deciso di utilizzare questi per occupare una sola porta GPIO
 *
*/

void SPI_GPIO_Inits()
{
	GPIO_Handle_t SPIPins;

	SPIPins.pGPIOx = GPIOI;
	SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5U;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	// Configure SCLK
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_1;
	GPIO_Init(&SPIPins);

	// Configure NSS
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;
	GPIO_Init(&SPIPins);

	SPIPins.pGPIOx = GPIOB;

	// Configure MOSI
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
	GPIO_Init(&SPIPins);

	// Configure MISO
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
	GPIO_Init(&SPIPins);
}

void SPI2_Inits(SPI_Handle_t* pSPIHandle)
{
	pSPIHandle->pSPIx = SPI2;
	pSPIHandle->SPIConfig.BusConfig = SPI_BUS_CONFIG_FULLDUPLEX;
	pSPIHandle->SPIConfig.DeviceMode = SPI_DEVICE_MODE_MASTER;
	pSPIHandle->SPIConfig.SclkSpeed = SPI_SCLK_SPEED_DIV_8; // generate serial clock of 8 MHz
	pSPIHandle->SPIConfig.DFF = SPI_DFF_8BITS;
	pSPIHandle->SPIConfig.CPOL = SPI_CPOL_LOW;
	pSPIHandle->SPIConfig.CPHA = SPI_CPHA_LOW;
	pSPIHandle->SPIConfig.SSM = SPI_SSM_DI;	// Hardware slave management

	SPI_Init(pSPIHandle);
	SPI2->CR2 |= (1U << SPI_CR2_SSOE) | (1U << SPI_CR2_NSSP);
}

void GPIO_ButtonInit(GPIO_Handle_t* pGPIOButton, GPIO_Handle_t* pGPIOLed)
{
	// Configurazione User Button ****************************************
	pGPIOButton->pGPIOx = GPIOI;
	pGPIOButton->GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_11;	// il bottone è connesso al pin 11 della porta GPIO I
	pGPIOButton->GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;		// La modalita è "Input"
	pGPIOButton->GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	pGPIOButton->GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;	// non abbiamo bisogno delle resistenze di Pull Up o Pull Down

	// Configurazione LED ****************************************
	pGPIOLed->pGPIOx = GPIOI;
	pGPIOLed->GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_1;
	pGPIOLed->GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	pGPIOLed->GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_HIGH;
	pGPIOLed->GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	pGPIOLed->GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	// Inizializzazione delle Periferiche utilizzate
	GPIO_Init(pGPIOButton);
	GPIO_Init(pGPIOLed);
}

int main(void)
{
	SPI_Handle_t SPI2Handle;
	GPIO_Handle_t GPIO_Button;
	GPIO_Handle_t GPIO_Led;

	// this function is used to initialize the GPIO Ping to behave as SPI2 Pins
	SPI_GPIO_Inits();
	SPI2_Inits(&SPI2Handle);

	/*
	 * making SSOE 1 does NSS output enable
	 * The NSS pin is automatically managed by the hardware
	 * When SPE=1, NSS will be pulled to low
	 * and when SPE=0 NSS will be set to high
	 * */
	SPI_SSOE_Config(SPI2Handle.pSPIx, ENABLE);

	GPIO_ButtonInit(&GPIO_Button, &GPIO_Led);

	while(1)
	{
		while( GPIO_ReadFromInputPin(GPIO_Button.pGPIOx, GPIO_Button.GPIO_PinConfig.GPIO_PinNumber) )
		{
			delay(5000);// Debounce the button

			SPI_PeripheralControl(SPI2Handle.pSPIx, ENABLE);	// Enable the SPI2 peripheral

			GPIO_WriteToOutputPin(GPIO_Led.pGPIOx,GPIO_Led.GPIO_PinConfig.GPIO_PinNumber,HIGH);	// Turn on the LED

			uint8_t data = 0xAA;
			//uint8_t dataLength = strlen((char*)&data);

			//SPI_SendData(SPI2Handle.pSPIx, &dataLength, 1U);	// first send message lenght information
			//delay(1);
			SPI_SendData(SPI2Handle.pSPIx, &data, 1U);	// Then Send The Actual Data

			while(SPI_GetFlagStatus(SPI2, SPI_BSY_FLAG));	// Before Closing the communication confirm that SPI is not busy

			// Disable the SPI2 peripheral
			SPI_PeripheralControl(SPI2Handle.pSPIx, DISABLE);
		}
		// Turn off the LED
		GPIO_WriteToOutputPin(GPIO_Led.pGPIOx,GPIO_Led.GPIO_PinConfig.GPIO_PinNumber,LOW);

	}

	return 0;
}

