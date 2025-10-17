// ------------------------------------------------------------------------------------------------
/* TGE CEGEP ST-Jean-sur-Richelieu - www.cstjean.qc.ca
   COPYRIGHT (c) 2017-2025 BY TGE CEGEP ST-Jean-sur-Richelieu. ALL RIGHTS RESERVED. NO PART OF
   THIS PROGRAM OR PUBLICATION MAY BE REPRODUCED, TRANSMITTED, TRANSCRIBED, STORED IN A RETRIEVAL
   SYSTEM, OR TRANSLATED INTO ANY LANGUAGE OR COMPUTER LANGUAGE IN ANY FORM OR BY ANY MEANS,
   ELECTRONIC, MECHANICAL, MAGNETIC, OPTICAL, CHEMICAL, MANUAL, OR OTHERWISE, WITHOUT THE PRIOR
   WRITTEN PERMISSION OF TGE DEPARTMENT.
*/
// ------------------------------------------------------------------------------------------------
/*!@file
   @brief

   @author Eliot Gaudreau
   @version 1.0
*/
// ------------------------------------------------------------------------------------------------

#include "STM32L4xx_HAL.h"
#include "VCP_lib.h"
#include "HT16K33_lib.h"
// ================================================================================================
// ================================================================================================
//            PRIVATE DEFINE DECLARATION
// ================================================================================================
// ================================================================================================
#define ADRESSE_ECRIT_HT16K 0xE0
#define ADRESSE_LECTURE_HT16K 0xE1

// ================================================================================================
// ================================================================================================
//            PRIVATE MACRO DEFINITION
// ================================================================================================
// ================================================================================================

// ================================================================================================
// ================================================================================================
//            PRIVATE STRUCTURE DECLARATION
// ================================================================================================
// ================================================================================================
typedef enum codeErreur_e
{
	OK 				 	= 0x0C, // Hal_ok
	SYSTEM_SET_ERROR 	= 0x0E, // code erreur si l'oscillateur n'à pas été init
	DISPLAY_SET_ERROR 	= 0xDE, // code erreur si le display n'à pas été init
	OUT_OF_DISPLAY_RAM	= 0x4E, // code erreur si la position dépasse le tableau du diplayRam
	SEND_LED_ERROR		= 0x5E, // code erreur si displayRam n'à pas été envoyer

}codeErreur_e;




// ================================================================================================
// ================================================================================================
//            PRIVATE VARIABLE DECLARATION
// ================================================================================================
// ================================================================================================
uint8_t  CMD_INIT[3] = {0x21,0x81, 0xEF};

uint8_t displayRam[17];
uint8_t result = 0x00;
I2C_HandleTypeDef* pi2c;
// ================================================================================================
// ================================================================================================
//            PRIVATE FUNCTION DECLARATION
// ================================================================================================
// ================================================================================================

// ================================================================================================
// ================================================================================================
//            PUBLIC FUNCTION SECTION
// ================================================================================================
// ================================================================================================


/*
 * @brief inisialise le ht16k33.
 *
 * @param 	i2c		:	le i2c utile pour la cmd HAL.
 * @param	address	:	l'adresse du ht16k33.
 * @param	timeout	:	temps avant que la cmd arrête
 *
 * @return le resultat de l'init, pour voir s'il y a une erreur.
 */
uint8_t initHT16k(I2C_HandleTypeDef *i2c, uint8_t address, uint16_t timeout)
{
	HAL_StatusTypeDef status;
	if(HAL_I2C_Init(i2c) == HAL_OK)
	{
		pi2c = i2c;
		result = OK;
	}
	else
	{
		while(1);
	}

	status = HAL_I2C_Master_Transmit(i2c, address, CMD_INIT, 1, timeout);


	if(status == HAL_OK)
	  {
		HAL_Delay(2);
		status = HAL_I2C_Master_Transmit(i2c, address, &CMD_INIT[1], 1, timeout);
		HAL_I2C_Master_Transmit(i2c, address, &CMD_INIT[2], 1, timeout);
		if(status == HAL_OK)
		  {

			  result = OK;
		  }
		else if( status == HAL_BUSY)
		  {
			  result = DISPLAY_SET_ERROR;

		  }
		  else if( status == HAL_TIMEOUT)
		  {
			  result = DISPLAY_SET_ERROR;

		  }
		  else
		  {
			  result = DISPLAY_SET_ERROR;

		  }
	  }
	  else if( status == HAL_BUSY)
	  {
		  result = SYSTEM_SET_ERROR;

	  }
	  else if( status == HAL_TIMEOUT)
	  {
		  result = SYSTEM_SET_ERROR;

	  }
	  else
	  {
		  result = SYSTEM_SET_ERROR;

	  }
	return result;
}
/*
 * @brief met les donner dans le tableau de RAM.
 *
 * @param 	pos  position du tableau où écrire la valeur.
 * @param	val  valeur à écrire dans le tableau.
 *
 * @return renvoi un code pour voir s'il y a une erreur.
 */
uint8_t setDisplay(uint8_t pos, uint8_t val)
{

	if( pos < sizeof(displayRam))
	{
		displayRam[pos] = val;
		result = OK;
	}
	else
	{
		result = OUT_OF_DISPLAY_RAM;
	}
	return result;
}
/*
 * @brief envoie le tableau de RAM.
 *
 * @param 	i2c		:	le i2c utile pour la cmd HAL.
 * @param	address	:	l'adresse du ht16k33.
 * @param	timeout	:	temps avant que la cmd arrête
 *
 * @return renvoi un code pour voir s'il y a une erreur.
 */
uint8_t sendLed(uint8_t address, uint16_t timeout)
{
	HAL_StatusTypeDef status;
	//displayRam[0] = 0x00;
	status = HAL_I2C_Master_Transmit(pi2c, address, displayRam, sizeof(displayRam), timeout);

	if (status == HAL_OK)
	{
	    for (uint8_t i = 0; i < sizeof(displayRam); i++)
	    {
	        displayRam[i] = 0;
	    }
	    result = OK;
	}
	else if (status == HAL_BUSY)
	{
	    result = SEND_LED_ERROR;
	}
	else if (status == HAL_TIMEOUT)
	{
	    result = SEND_LED_ERROR;
	}
	else
	{ // HAL_ERROR
	    result = SEND_LED_ERROR;
	}

	return result;
}
/*
 * @brief permet de faire blinker les led.
 *
 * @param 	i2c		:	le i2c utile pour la cmd HAL.
 * @param	address	:	l'adresse du ht16k33.
 * @param	timeout	:	temps avant que la cmd arrête
 * @param 	blinkSpeed		:	vitesse de blink des led.
 *
 * @return renvoi un code pour voir s'il y a une erreur.
 */
uint8_t blink(uint8_t address, uint16_t timeout, blinkSpeed_e blinkSpeed)
{
	if(HAL_I2C_Master_Transmit(pi2c, address, &blinkSpeed, 1, timeout) == HAL_OK)
	  {
		  result = OK;
	  }
	  else
	  {
		  result = DISPLAY_SET_ERROR;

	  }
	return result;
}
/*
 * @brief permet de faire changer l'intensiter des led.
 *
 * @param 	i2c		:	le i2c utile pour la cmd HAL.
 * @param	address	:	l'adresse du ht16k33.
 * @param	timeout	:	temps avant que la cmd arrête
 * @param 	dimmingSet	:	luminositer des led.
 *
 * @return renvoi un code pour voir s'il y a une erreur.
 */
uint8_t dimming(uint8_t address, uint16_t timeout, dimmingSet_e dimmingSet)
{
	if(HAL_I2C_Master_Transmit(pi2c, address, &dimmingSet, 1, timeout) == HAL_OK)
	  {
		  result = OK;
	  }
	  else
	  {
		  result = DISPLAY_SET_ERROR;

	  }
	return result;
}


// ================================================================================================
// ================================================================================================
//            PRIVATE FUNCTION SECTION
// ================================================================================================
// ================================================================================================
