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

   @author TODO
   @version 1.0
*/
// ------------------------------------------------------------------------------------------------

#ifndef INC_HT16K33_LIB_H_
#define INC_HT16K33_LIB_H_

#include <stdio.h>
#include <stdbool.h>
#include <stdarg.h>
#include <string.h>
#include "STM32L4xx_HAL.h"
// ================================================================================================
// ================================================================================================
//            DEFINE DECLARATION
// ================================================================================================
// ================================================================================================

// ================================================================================================
// ================================================================================================
//            ENUM DECLARATION
// ================================================================================================
// ================================================================================================
typedef enum blinkSpeed_e
{
	BLINK_FAST = 0x83,
	BLINK_MID= 0x85,
	BLINK_SLOW = 0x87,
	BLINK_STOP = 0x81,
}blinkSpeed_e;

typedef enum dimmingSet_e
{
	DIMMING1	= 0xE0,
	DIMMING2	= 0xE1,
	DIMMING3	= 0xE2,
	DIMMING4	= 0xE3,
	DIMMING5	= 0xE4,
	DIMMING6	= 0xE5,
	DIMMING7	= 0xE6,
	DIMMING8	= 0xE7,
	DIMMING9	= 0xE8,
	DIMMING10	= 0xE9,
	DIMMING11	= 0xEA,
	DIMMING12	= 0xEB,
	DIMMING13	= 0xEC,
	DIMMING14	= 0xED,
	DIMMING15	= 0xEE,
	DIMMING16	= 0xEF,

}dimmingSet_e;
// ================================================================================================
// ================================================================================================
//            STRUCTURE DECLARATION
// ================================================================================================
// ================================================================================================

// ================================================================================================
// ================================================================================================
//            EXTERNAL FUNCTION DECLARATION
// ================================================================================================
// ================================================================================================




uint8_t initHT16k(I2C_HandleTypeDef *i2c, uint8_t address, uint16_t timeout);
uint8_t setDisplay(uint8_t pos, uint8_t val);
uint8_t sendLed(uint8_t address, uint16_t timeout);
uint8_t blink(uint8_t address, uint16_t timeout, blinkSpeed_e blinkSpeed);
uint8_t dimming(uint8_t address, uint16_t timeout, uint8_t dimmingSet);
#endif /* INC_HT16K33_LIB_H_ */

