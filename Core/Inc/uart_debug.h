/*
 * uart_debug.h
 *
 *  Created on: May 11, 2026
 *      Author: emman
 */

#ifndef INC_UART_DEBUG_H_
#define INC_UART_DEBUG_H_

#include "main.h" //This heps to access the HAL functions

void UART_Debug_Init(UART_HandleTypeDef * huart);

void UART_Debug_Print(char * msg);

void UART_Debug_PrintFloat(char * label, float value);

void UART_Debug_PrintReg(char * label, uint8_t reg);



#endif /* INC_UART_DEBUG_H_ */
