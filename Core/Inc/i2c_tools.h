/*
 * i2c_tools.h
 *
 *  Created on: May 12, 2026
 *      Author: emman
 */

#include "main.h"



#ifndef INC_I2C_TOOLS_H_
#define INC_I2C_TOOLS_H_


void I2C_Tools_Init(I2C_HandleTypeDef * hi2c);

void I2C_Scan(void);

uint8_t I2C_ReadRegister(uint8_t addr, uint8_t reg, char *name);

uint8_t I2C_WriteRegister(uint8_t addr, uint8_t reg, uint8_t value);


#endif /* INC_I2C_TOOLS_H_ */
