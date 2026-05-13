/*
 * stts22h.c
 *
 *  Created on: May 13, 2026
 *      Author: emman
 */

#include "stts22h.h"
#include "i2c_tools.h"

#define ADDR 		0x3F
#define CTRL 		0x04
#define WHOAMI 		0x01
#define STATUS 		0x05
#define TEMPL_OUT	0x06
#define TEMPH_OUT 	0x07
#define LOW_ODR		(1 << 7)

void STTS22H_Init(void){
	uint8_t ctrl;

	ctrl = I2C_ReadRegister(0X3F, 0X04, "Control");

	 ctrl &= ~(1 << 7);

	 ctrl |= (1 << 2);

	 I2C_WriteRegister(0x3F, 0x04, ctrl);

}


static void STTS22H_BusyWait(void) {
	while (I2C_ReadRegister(ADDR, STATUS, "Status") & 0x01) {
//		Wait
	}
}

static int16_t I2C_ReadTemperature(void){ // This function is not called in any other file... tus the reason why we call it static to make it very private to this file
	uint8_t temp_l = I2C_ReadRegister(ADDR, TEMPL_OUT, "temp_low"); /*Never read hardware registers into signed data types*/
	uint8_t temp_h = I2C_ReadRegister(ADDR, TEMPH_OUT, "temp_high");

	return (int16_t) (temp_h << 8 | temp_l);
}

float STTS22H_LOW_ODR(void) {
	float temperature = 0; // Mark you that this is a local variable and is defined in the function...directly stored to stack memory!

	// If I made it static, it would be stored in .data if I initialized it to a value besides 0, lest it would be stored in .bss

	uint8_t ctrl = I2C_ReadRegister(ADDR, CTRL, "Control");
//	Before switching between modes, we are required to put Free-run and LOW odr bits to 0.

	ctrl &= ~(1 << 7);
	ctrl &= ~(1 << 2);

	STTS22H_BusyWait();
	I2C_WriteRegister(ADDR, CTRL, LOW_ODR);
	int16_t raw = I2C_ReadTemperature();

	temperature = raw / 100.0f;

	return temperature;

}


/*
static uint8_t SET_FREE_RUN_MODE(STTS22H_Mode mode) {

	uint8_t ctrl = I2C_ReadRegister(ADDR, CTRL, "Control");

	This is the requirement that before switching between modes you need to first power down free run and low ODR bits

	ctrl &= ~(1 << 2);
	ctrl &= ~(1 << 7);

	ctrl |= (1 << 2);

	switch (mode) {

	case MODE_25HZ:
		ctrl &= ~(3 << 4);
		break;

	case MODE_50HZ:
		ctrl &= ~(3 << 4);
		ctrl |= (1 << 4);
		break;

	case MODE_100HZ:
		ctrl &= ~(3 << 4);
		ctrl |= (2 << 4);
		break;

	case MODE_200HZ:
		ctrl &= ~(3 << 4);
		ctrl |= (3 << 4);
		break;

	default:
//			return STTS22H_ERROR;

//		printf("Enter the correct value\n\r");
		break;

	}

//		I2C_WriteRegister(ADDR, CTRL, ctrl);
//
//		STTS22H_BusyWait();
//		int16_t raw = I2C_ReadTemperature();
//		return raw / 100.0f;

	return ctrl;

}*/


