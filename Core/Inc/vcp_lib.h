// ------------------------------------------------------------------------------------------------
/* TGE CEGEP ST-Jean-sur-Richelieu - www.cstjean.qc.ca
   COPYRIGHT (c) 2017-2025 BY TGE CEGEP ST-Jean-sur-Richelieu. ALL RIGHTS RESERVED. NO PART OF
   THIS PROGRAM OR PUBLICATION MAY BE REPRODUCED, TRANSMITTED, TRANSCRIBED, STORED IN A RETRIEVAL
   SYSTEM, OR TRANSLATED INTO ANY LANGUAGE OR COMPUTER LANGUAGE IN ANY FORM OR BY ANY MEANS,
   ELECTRONIC, MECHANICAL, MAGNETIC, OPTICAL, CHEMICAL, MANUAL, OR OTHERWISE, WITHOUT THE PRIOR
   WRITTEN PERMISSION OF TGE DEPARTMENT.
*/
// ------------------------------------------------------------------------------------------------
/*!@file vcp_lib.h
   @brief Fichier header pour le module de console

   @author Eliot Gaudreau
   @version 1.0
*/
// ------------------------------------------------------------------------------------------------

#ifndef INC_VCP_LIB_H_
#define INC_VCP_LIB_H_

#include <stdarg.h>
#include <stdio.h>
#include <stdbool.h>

#include "stm32l4xx_hal.h"

// ================================================================================================
// ================================================================================================
//            DEFINE DECLARATION
// ================================================================================================
// ================================================================================================

#define VCP_SCANF_BUF 128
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
typedef struct {
    char buffer[VCP_SCANF_BUF];
    uint8_t index;
} vcp_scanf_state_t;

static vcp_scanf_state_t scanfState = { .buffer = {0}, .index = 0 };
// ================================================================================================
// ================================================================================================
//            EXTERNAL FUNCTION DECLARATION
// ================================================================================================
// ================================================================================================

bool vcp_init(UART_HandleTypeDef* pUartHandle);

uint16_t vcp_putchar(const char c);
uint16_t vcp_puts(const char* string);
uint16_t vcp_printf(const char* fmt, ...);
uint16_t vcp_scanf(const char* ftm, ...);
void vcp_clrScr(void);
void vcp_setCursor(void);
void vcp_eraseLine(void);

void vcp_test(void);

#endif /* INC_VCP_LIB_H_ */

