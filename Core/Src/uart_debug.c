/*
 * uart_debug.c
 *
 *  Created on: May 11, 2026
 *      Author: emman
 */
#include "uart_debug.h"

#include <string.h>
#include <stdio.h>

static UART_HandleTypeDef * uart_handle;

void UART_Debug_Init(UART_HandleTypeDef * huart){
	uart_handle = huart;
}

void UART_Debug_Print(char * msg){

	HAL_UART_Transmit(uart_handle, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);

}

void UART_Debug_PrintFloat(char * label, float value){

	char msg[64];

	snprintf(msg, sizeof(msg), "%s : %.2f\n\r", label, value);

	UART_Debug_Print(msg);
}

void UART_Debug_PrintReg(char * label, uint8_t reg){

	char msg[64];

	snprintf(msg, sizeof(msg), "%s : 0x%02X\n\r", label, reg);

	UART_Debug_Print(msg);
}

