// ------------------------------------------------------------------------------------------------
/* TGE CEGEP ST-Jean-sur-Richelieu - www.cstjean.qc.ca
   COPYRIGHT (c) 2017-2025 BY TGE CEGEP ST-Jean-sur-Richelieu. ALL RIGHTS RESERVED. NO PART OF
   THIS PROGRAM OR PUBLICATION MAY BE REPRODUCED, TRANSMITTED, TRANSCRIBED, STORED IN A RETRIEVAL
   SYSTEM, OR TRANSLATED INTO ANY LANGUAGE OR COMPUTER LANGUAGE IN ANY FORM OR BY ANY MEANS,
   ELECTRONIC, MECHANICAL, MAGNETIC, OPTICAL, CHEMICAL, MANUAL, OR OTHERWISE, WITHOUT THE PRIOR
   WRITTEN PERMISSION OF TGE DEPARTMENT.
*/
// ------------------------------------------------------------------------------------------------
/*!@file vcp_lib.c
   @brief

   @author Eliot Gaudreau
   @version 1.0
*/
// ------------------------------------------------------------------------------------------------

#include "vcp_lib.h"

// ================================================================================================
// ================================================================================================
//            PRIVATE DEFINE DECLARATION
// ================================================================================================
// ================================================================================================
#define VCP_VERSION "1.0"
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
//            PRIVATE VARIABLE DECLARATION
// ================================================================================================
// ================================================================================================

// Keep the memory location of the handle locally to avoid external reference
UART_HandleTypeDef* pUart;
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
 * @brief Initialize the debug serial port.
 *
 * @param pUartHandle pointer to the UART handle.
 *
 * @return true in case of success, false otherwise
 */
bool vcp_init(UART_HandleTypeDef* pUartHandle)
{
	bool retCode = false;

	if(pUartHandle !=NULL)
	{
		pUart = pUartHandle;
		retCode = true;
	}

	return retCode;
}

/*
 * @brief Send a character to the debug serial port.
 *
 * @param character to be sent.
 *
 * @return number of character sent.
 */
uint16_t vcp_putchar(const char c)
{
	uint16_t nbrChar = 0;

	if(HAL_UART_Transmit(pUart, (const uint8_t *)&c, 1, 100) == HAL_OK)
	{
		nbrChar = 1;
	}

	return nbrChar;
}

/*
 * @brief Send a string to the debug serial port.
 *
 * @param string to be sent.
 *
 * @return number of character sent.
 */
uint16_t vcp_puts(const char* string)
{
	char		txBuffer[128];
	uint16_t	txLen	= 0;
	uint16_t	nbrChar	= 0;

	txLen = sniprintf(txBuffer, sizeof(txBuffer), "%s", string);

	if(HAL_UART_Transmit(pUart, (const uint8_t *)txBuffer, txLen, 100) == HAL_OK)
	{
		nbrChar = txLen;
	}

	return nbrChar;
}

/*
 * @brief Send a format string to the debug serial port.
 *
 * @param fmt  format.
 * @param ...  list of parameter to process.
 *
 * @return number of character sent.
 */
uint16_t vcp_printf(const char* fmt, ...)
{
	char		txBuffer[128];
	va_list		v1;
	uint16_t	txLen	= 0;
	uint16_t	nbrChar	= 0;

	va_start(v1, fmt);
	txLen = vsniprintf(txBuffer, sizeof(txBuffer), fmt, v1);
	va_end(v1);

	if(HAL_UART_Transmit(pUart, (const uint8_t *)txBuffer, txLen, 100) == HAL_OK)
	{
		nbrChar = txLen;
	}

	return nbrChar;
}

/*uint16_t vcp_scanf(const char* fmt, ...)
{
    char rxBuffer[128];
    char c;
    int idx = 0;
    va_list args;

    // Lire caractère par caractère jusqu'à \r ou \n
    //while (1)
    //{
        if (HAL_UART_Receive(pUart, (uint8_t*)&c, 1, HAL_MAX_DELAY) == HAL_OK)
        {
            // Echo pour voir ce qu’on tape (optionnel)
            vcp_putchar(c);

            if (c == '\r' || c == '\n')
            {
                rxBuffer[idx] = '\0'; // Fin de la string
                //break;
            }
            else if (idx < sizeof(rxBuffer) - 1)
            {
                rxBuffer[idx++] = c;
            }
        }
    //}

    // Parser la ligne reçue avec vsnprintf
    va_start(args, fmt);
    int parsed = vsscanf(rxBuffer, fmt, args);
    va_end(args);

    return parsed; // nb de champs remplis
}*/

/*
 * @brief receive a format string to the debug serial port.
 *
 * @param fmt  format.
 * @param ...  list of parameter to process.
 *
 * @return if the line is complete
 */

uint16_t vcp_scanf(const char* format, ...)
{
    char caractereRecu;
    va_list arguments;
    uint16_t nombreValeursLues = 0;

    // Lire un seul caractère à la fois (non bloquant, timeout = 0)
    if (HAL_UART_Receive(pUart, (uint8_t*)&caractereRecu, 1, 0) == HAL_OK)
    {
        // Affiche le caractère tapé dans le terminal (effet écho)
        vcp_putchar(caractereRecu);

        // Si on a appuyé sur Entrée (\r ou \n), on traite la ligne complète
        if (caractereRecu == '\r' || caractereRecu == '\n')
        {
            // Ajouter le caractère de fin de chaîne pour terminer la ligne
            scanfState.buffer[scanfState.index] = '\0';

            // On utilise vsscanf pour extraire les données en fonction du format demandé
            va_start(arguments, format);
            nombreValeursLues = vsscanf(scanfState.buffer, format, arguments);
            va_end(arguments);

            // Réinitialiser l’index pour pouvoir lire une nouvelle ligne après
            scanfState.index = 0;
        }
        else if (scanfState.index < VCP_SCANF_BUF - 1)
        {
            // Ajouter le caractère reçu dans le buffer
            scanfState.buffer[scanfState.index++] = caractereRecu;
        }
    }

    // Retourner le nombre de valeurs extraites, ou 0 si la ligne n’est pas encore terminée
    return nombreValeursLues;
}

/*
 * @brief test the VCP library.
 *
 * @param none.
 *
 * @return none.
 */
void vcp_test(void)
{
	vcp_printf("\r\n\r\n");
	vcp_printf("VCP DEBUG LIBRARY: version(%s) \r\n ", VCP_VERSION);

	for(int i=0; i<26 ; i++)
	{
		vcp_putchar('a'+i);
	}
	vcp_putchar(0xD);
	vcp_putchar(0xA);

	vcp_puts("Test Completed");
	vcp_puts("\r\n\r\n");
}

/*
 * @brief use to clear the screen of the console.
 *
 * @param none.
 *
 * @return none.
 */
void vcp_clrScr(void)
{
	vcp_printf("\033[2J");
}

/*
 * @brief use to set the cursor to (0.0).
 *
 * @param none.
 *
 * @return none.
 */
void vcp_setCursor(void)
{
	vcp_printf("\033[H");
}

/*
 * @brief use to clear just one line.
 *
 * @param none.
 *
 * @return none.
 */
void vcp_eraseLine(void)
{
	vcp_printf("\033[2K");
}

// ================================================================================================
// ================================================================================================
//            PRIVATE FUNCTION SECTION
// ================================================================================================
// ================================================================================================
