/*
 * stm32f746_spi_driver.h
 *
 *  Created on: 12 nov 2026
 *      Author: drbg
 */

#ifndef INC_STM32F746_SPI_DRIVER_H_
#define INC_STM32F746_SPI_DRIVER_H_

#include "stm32f746xx.h"

/*
 * Configuration Structure For SPIx peripheral
 * */
typedef struct
{
	uint8_t DeviceMode;
	uint8_t BusConfig;
	uint8_t SclkSpeed;
	uint8_t DFF;
	uint8_t CPOL;
	uint8_t CPHA;
	uint8_t SSM;
}SPI_Config_t;

/*
 * Handle Structure for SPIx peripheral
 * */
typedef struct
{
	SPI_RegDef_t *pSPIx;
	SPI_Config_t SPIConfig;
}SPI_Handle_t;

/*
 * @SPI Device Mode
 * */
#define SPI_DEVICE_MODE_MASTER 	1
#define SPI_DEVICE_MODE_SLAVE 	0

/*
 * @SPI Bus Config
 * */
#define SPI_BUS_CONFIG_FULLDUPLEX		1
#define SPI_BUS_CONFIG_HALFDUPLEX		2
#define SPI_BUS_CONFIG_SIMPLEX_TXONLY	3
#define SPI_BUS_CONFIG_SIMPLEX_RXONLY	4

/*
 * @SPI Clock Speed
 * */
#define SPI_SCLK_SPEED_DIV_2			0
#define SPI_SCLK_SPEED_DIV_4			1
#define SPI_SCLK_SPEED_DIV_8			2
#define SPI_SCLK_SPEED_DIV_16			3
#define SPI_SCLK_SPEED_DIV_32			4
#define SPI_SCLK_SPEED_DIV_64			5
#define SPI_SCLK_SPEED_DIV_128			6
#define SPI_SCLK_SPEED_DIV_256			7

/*
 * @SPI Data Size (Data Frame Format)
 * */
#define SPI_DFF_4BITS 			3
#define SPI_DFF_5BITS 			4
#define SPI_DFF_6BITS 			5
#define SPI_DFF_7BITS 			6
#define SPI_DFF_8BITS 			7
#define SPI_DFF_9BITS 			8
#define SPI_DFF_10BITS 			9
#define SPI_DFF_11BITS 			10
#define SPI_DFF_12BITS 			11
#define SPI_DFF_13BITS 			12
#define SPI_DFF_14BITS 			13
#define SPI_DFF_15BITS 			14
#define SPI_DFF_16BITS 			15

/*
 * @SPI Clock Polarity
 * */
#define SPI_CPOL_HIGH 	1
#define SPI_CPOL_LOW 	0

/*
 * @SPI Clock Phase
 * */
#define SPI_CPHA_HIGH 	1
#define SPI_CPHA_LOW 	0

/*
 * @SPI Slave Select Management
 * */
#define SPI_SSM_EN 		1
#define SPI_SSM_DI		0

/*
 * SPI related Flag Definitions
 * */
#define SPI_RXNE_FLAG 			( 	1U << SPI_SR_RXNE 	)
#define SPI_TXE_FLAG 			( 	1U << SPI_SR_TXE 	)
#define SPI_CHSIDE_FLAG			( 	1U << SPI_SR_CHSIDE )
#define SPI_UDR_FLAG			( 	1U << SPI_SR_UDR 	)
#define SPI_CRCERR_FLAG			( 	1U << SPI_SR_CRCERR	)
#define SPI_MODF_FLAG			(	1U << SPI_SR_MODF 	)
#define SPI_OVR_FLAG			( 	1U << SPI_SR_OVR 	)
#define SPI_BSY_FLAG			( 	1U << SPI_SR_BSY 	)
#define SPI_FRE_FLAG			( 	1U << SPI_SR_FRE 	)
#define SPI_FRLVL_FLAG			( 	1U << SPI_SR_FRLVL 	)
#define SPI_FTLVL_FLAG			( 	1U << SPI_SR_FTLVL 	)


/***************************************************************************************
* 								API functions Definitions
****************************************************************************************/

/*
* Peripheral Clock Setup
*/
void SPI_PeripheralClockControl(SPI_RegDef_t *pSPIx, uint8_t EnableOrDisable);

void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t EnableOrDisable);

void SPI_SSI_Config(SPI_RegDef_t *pSPIx, uint8_t EnableOrDisable);

void SPI_SSOE_Config(SPI_RegDef_t *pSPIx, uint8_t EnableOrDisable);

/*********************************************************************
 * @fn      		  - SPI_DeInit
 *
 * @brief             - This function Initializes the given SPI peripheral
 *
 * @param[in]         - base address of the spi peripheral
 */
void SPI_Init(SPI_Handle_t *pSPIHandle);

/*********************************************************************
 * @fn      		  - SPI_DeInit
 *
 * @brief             - This function resets all the registers of the given SPI peripheral
 *
 * @param[in]         - base address of the spi peripheral
 */
void SPI_DeInit(SPI_RegDef_t *pSPIx);


uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t FlagName);

/*
* Data Send and Receive
*/
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t lenght);
void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t lenght);

/*
* IRQ Configuration and ISR Handling
*/
void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnableOrDisable);// We could also add the parameter "IRQGrouping"
void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint8_t IRQPriority);
void SPI_IRQHandling(SPI_Handle_t *pHandle);

#endif /* INC_STM32F746_SPI_DRIVER_H_ */
