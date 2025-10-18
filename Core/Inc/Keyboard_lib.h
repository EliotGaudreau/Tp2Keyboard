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

#ifndef INC_KEYBOARD_LIB_H_
#define INC_KEYBOARD_LIB_H_

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

// ================================================================================================
// ================================================================================================
//            DEFINE DECLARATION
// ================================================================================================
// ================================================================================================
#define BREAK_CODE 0xF0
#define START_MAJ 0x41
#define STOP_MAJ 0x5A
#define START_MIN 0x61
#define STOP_MIN 0x7A
#define START_NBR 0x30
#define STOP_NBR 0x39
#define SPACE 0x20
#define BACK_SPACE 0x08
#define ENTER 0x0D
#define SHIFT 0x0F
#define CAPS_LOCK 0xFB
#define SPECIAL_CARA_START 0x21
#define SPECIAL_CARA_STOP 0x2f
#define POINT_INTEROGATION 0x3F
//#define CAPS_LOCK
// ================================================================================================
// ================================================================================================
//            ENUM DECLARATION
// ================================================================================================
// ================================================================================================



// ================================================================================================
// ================================================================================================
//            STRUCTURE DECLARATION
// ================================================================================================
// ================================================================================================
typedef struct touche_s
{
	uint8_t makeCode;
	uint8_t asciiCode;
	uint8_t asciiCodeShift;

}touche_t;
// ================================================================================================
// ================================================================================================
//            GLOBAL VARIABLE DECLARATION
// ================================================================================================
// ================================================================================================


// ================================================================================================
// ================================================================================================
//            EXTERNAL FUNCTION DECLARATION
// ================================================================================================
// ================================================================================================


uint8_t decoderData(uint16_t scanCode);
bool	checkParity(uint8_t code);
bool	isBreakCode(uint8_t scanCode);
uint8_t chercheTouche(uint8_t makeCode);
void toucheEffet(uint8_t asciiCode);

#endif /* INC_KEYBOARD_LIB_H_ */

