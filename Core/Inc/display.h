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

#ifndef INC_DISPLAY_H_
#define INC_DISPLAY_H_


#include <stdio.h>
#include <stdbool.h>
//#include <stdarg.h>
//#include <string.h>
//#include "STM32L4xx_HAL.h"
#include "vcp_lib.h"
#include "HT16K33_lib.h"
#include "main.h"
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
typedef enum color_e
{
	GREEN 	= 0x01,
	RED 	= 0x02,
	ORANGE 	= 0x03,
} color_e;

typedef enum compte_e
{
	SLIDE_COMPTE,
	INCREMENT_COMPTE,
	ANIMATION,
} compte_e;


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




void testLed(uint8_t address);
bool swCounterMode(void);
bool swManuMode(void);
bool boutonManu(void);
void numberCounter(color_e color);
void numberDecounter(color_e color);
void numberPlus(color_e color);
void numberSliderUp(color_e color);
void numberSliderDown(color_e color);
void clearMatrix(void);
void choixDeCompte(compte_e compte, color_e color);
void animation(color_e color);
void afficheCara(uint8_t asciiCode);
uint8_t findCara(uint8_t asciiCode);
#endif /* INC_DISPLAY_H_ */
