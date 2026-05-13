/*
 * stts22h.h
 *
 *  Created on: May 13, 2026
 *      Author: emman
 */

#include "main.h"

typedef enum {
	MODE_25HZ,
	MODE_50HZ,
	MODE_100HZ,
	MODE_200HZ
} STTS22H_Mode;


#ifndef INC_STTS22H_H_
#define INC_STTS22H_H_

void STTS22H_Init(void);

float STTS22H_TemperatureReading(STTS22H_Mode mode);

float STTS22H_LOW_ODR(void);


#endif /* INC_STTS22H_H_ */
