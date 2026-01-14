/*
 * as5600.h
 *
 *  Created on: Jan 12, 2026
 *      Author: Sanchit
 */

#ifndef INC_AS5600_H_
#define INC_AS5600_H_

#include "stm32g4xx_hal.h"

void startAngle();
void endAngle();
void as5600InitDefault();
void readRawAngle(int16_t *rot);

#endif /* INC_AS5600_H_ */
