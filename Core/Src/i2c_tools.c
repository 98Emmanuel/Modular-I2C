/*
 * i2c_tools.c
 *
 *  Created on: May 12, 2026
 *      Author: emman
 */


#include "i2c_tools.h"

#include "uart_debug.h"

I2C_HandleTypeDef * hi2c_handle;

void I2C_Tools_Init(I2C_HandleTypeDef * hi2c){
	hi2c_handle = hi2c;
}

void I2C_Scan(void){
	for(uint8_t addr = 1; addr < 127; addr ++){
		if(HAL_I2C_IsDeviceReady(hi2c_handle, addr << 1, 1, HAL_MAX_DELAY) == HAL_OK){
			UART_Debug_PrintReg("DeviceAddress", addr);
		}
	}
}

uint8_t I2C_ReadRegister(uint8_t addr, uint8_t reg, char *name){
	uint8_t data;

	HAL_I2C_Mem_Read(hi2c_handle, addr << 1, reg, I2C_MEMADD_SIZE_8BIT, &data, 1, HAL_MAX_DELAY);

//	UART_Debug_PrintReg(name, data);

	return data;

}

uint8_t I2C_WriteRegister(uint8_t addr, uint8_t reg, uint8_t value){

	HAL_I2C_Mem_Write(hi2c_handle, addr << 1, reg, I2C_MEMADD_SIZE_8BIT, &value, 1, HAL_MAX_DELAY);

	return value;


}

