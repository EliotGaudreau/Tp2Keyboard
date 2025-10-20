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

#include "Keyboard_lib.h"
#include "display.h"
// ================================================================================================
// ================================================================================================
//            PRIVATE DEFINE DECLARATION
// ================================================================================================
// ================================================================================================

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

// ================================================================================================
// ================================================================================================
//            PUBLIC VARIABLE DECLARATION
// ================================================================================================
// ================================================================================================
  uint8_t parityCode;


  touche_t toucheTab[] =
  {
	  {.makeCode = 0x1C, .asciiCode = 0x61, .asciiCodeShift = 0x41},		// A
	  {.makeCode = 0x32, .asciiCode = 0x62, .asciiCodeShift = 0x42},	// B
	  {.makeCode = 0x21, .asciiCode = 0x63, .asciiCodeShift = 0x43}, // C
	  {.makeCode = 0x23, .asciiCode = 0x64, .asciiCodeShift = 0x44}, // D
	  {.makeCode = 0x24, .asciiCode = 0x65, .asciiCodeShift = 0x45}, //
	  {.makeCode = 0x2B, .asciiCode = 0x66, .asciiCodeShift = 0x46},
	  {.makeCode = 0x34, .asciiCode = 0x67, .asciiCodeShift = 0x47},
	  {.makeCode = 0x33, .asciiCode = 0x68, .asciiCodeShift = 0x48},
	  {.makeCode = 0x43, .asciiCode = 0x69, .asciiCodeShift = 0x49},
	  {.makeCode = 0x3B, .asciiCode = 0x6A, .asciiCodeShift = 0x4A},
	  {.makeCode = 0x42, .asciiCode = 0x6B, .asciiCodeShift = 0x4B},
	  {.makeCode = 0x4B, .asciiCode = 0x6C, .asciiCodeShift = 0x4C},
	  {.makeCode = 0x3A, .asciiCode = 0x6D, .asciiCodeShift = 0x4D},
	  {.makeCode = 0x31, .asciiCode = 0x6E, .asciiCodeShift = 0x4E},
	  {.makeCode = 0x44, .asciiCode = 0x6F, .asciiCodeShift = 0x4F},
	  {.makeCode = 0x4D, .asciiCode = 0x70, .asciiCodeShift = 0x50},
	  {.makeCode = 0x15, .asciiCode = 0x71, .asciiCodeShift = 0x51},
	  {.makeCode = 0x2D, .asciiCode = 0x72, .asciiCodeShift = 0x52},
	  {.makeCode = 0x1B, .asciiCode = 0x73, .asciiCodeShift = 0x53},
	  {.makeCode = 0x2C, .asciiCode = 0x74, .asciiCodeShift = 0x54},
	  {.makeCode = 0x3C, .asciiCode = 0x75, .asciiCodeShift = 0x55},
	  {.makeCode = 0x2A, .asciiCode = 0x76, .asciiCodeShift = 0x56},
	  {.makeCode = 0x1D, .asciiCode = 0x77, .asciiCodeShift = 0x57},
	  {.makeCode = 0x22, .asciiCode = 0x78, .asciiCodeShift = 0x58},
	  {.makeCode = 0x35, .asciiCode = 0x79, .asciiCodeShift = 0x59},
	  {.makeCode = 0x1A, .asciiCode = 0x7A, .asciiCodeShift = 0x5A},
	  {.makeCode = 0x16, .asciiCode = 0x31, .asciiCodeShift = 0x21},
	  {.makeCode = 0x1E, .asciiCode = 0x32, .asciiCodeShift = 0x22},
	  {.makeCode = 0x26, .asciiCode = 0x33, .asciiCodeShift = 0x2F},
	  {.makeCode = 0x25, .asciiCode = 0x34, .asciiCodeShift = 0x24},
	  {.makeCode = 0x2E, .asciiCode = 0x35, .asciiCodeShift = 0x25},
	  {.makeCode = 0x36, .asciiCode = 0x36, .asciiCodeShift = 0x3F},
	  {.makeCode = 0x3D, .asciiCode = 0x37, .asciiCodeShift = 0x26},
	  {.makeCode = 0x3E, .asciiCode = 0x38, .asciiCodeShift = 0x2A},
	  {.makeCode = 0x46, .asciiCode = 0x39, .asciiCodeShift = 0x28},
	  {.makeCode = 0x45, .asciiCode = 0x30, .asciiCodeShift = 0x29},
      {.makeCode = 0x29, .asciiCode = 0x20}, // SPACE
  	  {.makeCode = 0x66, .asciiCode = 0x08}, // BackSpace
	  {.makeCode = 0x5A, .asciiCode = 0x0D}, // Enter
  	  {.makeCode = 0x12, .asciiCode = 0x0F, .asciiCodeShift = 0x0F}, // Left_Shift
  	  {.makeCode = 0x59, .asciiCode = 0x0F, .asciiCodeShift = 0x0F}, // Right_Shift
	  {.makeCode = 0x58, .asciiCode = 0xFB, .asciiCodeShift = 0xFB}  // CapsLock
  };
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

// ================================================================================================
// ================================================================================================
//            PRIVATE FUNCTION SECTION
// ================================================================================================
// ================================================================================================

extern bool shiftEnable;
extern bool capsLockEnable;
bool numLockEnable = false;
bool scrollLockEnable = false ;
extern bool isRead;
/*
 * @brief this function is use to divide the scan code.
 *
 * @param scanCode is the scanCode transmit by the keyboard.
 *
 * @return return the code of the key press
 */
uint8_t decoderData(uint16_t scanCode)
{

	uint8_t code;
	code = (scanCode & 0x1FE) >> 1; // 0000 0001 1111 1110
	parityCode = (scanCode & 0x200) >> 9;
	return code;
}

/*
 * @brief this function is use to check the parity.
 *
 * @param code is the code of the key press.
 *
 * @return true if the parity is ok, false otherwise
 */
bool checkParity(uint8_t code)
{
	uint8_t mask = 0x01;
	uint8_t i = 0;
	uint8_t numberOfOne = 0;
	uint8_t parityCalculate;
	bool parityOk = false;

	for(i = 0; i<8 ; i++)
	{
		if(((code & (mask << i)) >= 1))
		{
			numberOfOne++;
		}
	}

	parityCalculate = (numberOfOne % 2);

	if(parityCode != parityCalculate)
	{
		parityOk = true;
	}

	return parityOk;
}

/*
 * @brief this function check if the code is a breakCode.
 *
 * @param scanCode is the code of the key pressed.
 *
 * @return true if it's a breakCode or the code after, false otherwise
 */
bool isBreakCode(uint8_t scanCode)
{
	static bool isBreakCode = false;
	static uint8_t i = 0;
	//printf("\n\r scanCode: %x", scanCode);
	if(scanCode == BREAK_CODE)
	{

		isBreakCode = true;
		return isBreakCode;

	}

	if(isBreakCode)
	{
		i++;
		if(i == 3)
		{
			isBreakCode = false;
			i = 0;
		}

	}
	return isBreakCode;
}

/*
 * @brief this function search the asciiCode of the key.
 *
 * @param makeCode is the makeCode of the key pressed.
 *
 * @return the asciiCode of the key.
 */
uint8_t chercheTouche(uint8_t makeCode)
{
	uint8_t i = 0;
	uint8_t asciiCode = 0;

	for(i = 0; i < 42 ; i++)
	{
		if(makeCode == toucheTab[i].makeCode)
	    {
			if (shiftEnable || capsLockEnable)
			{
				asciiCode = toucheTab[i].asciiCodeShift;
			}
			else
			{
				asciiCode = toucheTab[i].asciiCode;
			}
	    }
	}
	return asciiCode;
}

/*void toucheEffet(uint8_t asciiCode) // faire un switch case plus propre
{
	static uint8_t enterCounter = 0;
	static uint8_t caraCounter[32] = {0};

	if(asciiCode >= START_MAJ && asciiCode <= STOP_MAJ)
	{
		afficheCara(asciiCode + 0x20);
		printf("%c", asciiCode);
		caraCounter[enterCounter] ++;
	}
	if(asciiCode >= START_MIN && asciiCode <= STOP_MIN)
	{
		afficheCara(asciiCode);
		printf("%c", asciiCode);
		caraCounter[enterCounter] ++;
	}
	else if(asciiCode >= START_NBR && asciiCode <= STOP_NBR)
	{
		afficheCara(asciiCode);
		printf("%c", asciiCode);
		caraCounter[enterCounter] ++;
	}
	else if (asciiCode == POINT_INTEROGATION)
	{
		printf("%c", asciiCode);
		caraCounter[enterCounter] ++;
	}
	else if (asciiCode == SPACE)
	{
		printf(" ");
		caraCounter[enterCounter] ++;
	}
	else if (asciiCode == BACK_SPACE)
	{
		printf("\033 \x7F");
		if (caraCounter[enterCounter] > 0)
		{
			caraCounter[enterCounter] --;
		}

		if (caraCounter[enterCounter] == 0 && enterCounter > 0)
		{
			printf("\033[A");
			enterCounter --;
			printf("\033[%dC",caraCounter[enterCounter]);
		}
	}
	else if (asciiCode == ENTER)
	{
		printf("\n\r");
		enterCounter ++;

	}
	else if (asciiCode == SHIFT)
	{
		shiftEnable = true;

	}
	else if (asciiCode == CAPS_LOCK)
	{
		if (capsLockEnable)
		{
			capsLockEnable = false;
		}
		else
		{
			capsLockEnable = true;
		}
	}
	else if (asciiCode >= SPECIAL_CARA_START && asciiCode <= SPECIAL_CARA_STOP)
	{
		printf("%c", asciiCode);
		caraCounter[enterCounter] ++;
	}
}*/

/*
 * @brief this function execute the action of the key.
 *
 * @param asciiCode is the ascii code of the key pressed.
 *
 * @return NONE
 */
void toucheEffet(uint8_t asciiCode)
{
	static uint8_t enterCounter = 0;
	static uint8_t caraCounter[32] = {0};

	if(asciiCode >= START_MAJ && asciiCode <= STOP_MAJ)
	{
		afficheCara(asciiCode + 0x20);
		printf("%c", asciiCode);
		caraCounter[enterCounter] ++;
	}
	if(asciiCode >= START_MIN && asciiCode <= STOP_MIN)
	{
		afficheCara(asciiCode);
		printf("%c", asciiCode);
		caraCounter[enterCounter] ++;
	}
	else if(asciiCode >= START_NBR && asciiCode <= STOP_NBR)
	{
		afficheCara(asciiCode);
		printf("%c", asciiCode);
		caraCounter[enterCounter] ++;
	}
	else if (asciiCode >= SPECIAL_CARA_START && asciiCode <= SPECIAL_CARA_STOP)
	{
		printf("%c", asciiCode);
		caraCounter[enterCounter] ++;
	}

	switch(asciiCode)
	{
		case POINT_INTEROGATION:
			printf("%c", asciiCode);
			caraCounter[enterCounter] ++;
			break;

		case SPACE:
			printf(" ");
			caraCounter[enterCounter] ++;
			break;

		case BACK_SPACE:
			printf("\033 \x7F");
			if (caraCounter[enterCounter] > 0)
			{
				caraCounter[enterCounter] --;
			}

			if (caraCounter[enterCounter] == 0 && enterCounter > 0)
			{
				printf("\033[A");
				enterCounter --;
				printf("\033[%dC",caraCounter[enterCounter]);
			}
			break;

		case ENTER:
			printf("\033[A");
			enterCounter ++;
			break;

		case SHIFT:
			shiftEnable = true;
			break;

		case CAPS_LOCK:
			if (capsLockEnable)
			{
				capsLockEnable = false;
			}
			else
			{
				capsLockEnable = true;
			}
			break;
	}

}
