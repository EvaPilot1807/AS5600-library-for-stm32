/*
 * as5600.c
 *
 *  Created on: Jan 12, 2026
 *      Author: Sanchit
 */

#include "as5600.h"

#define address (0x36 << 1)
#define zpos1 0x02
#define zpos2 0x01
#define mpos1 0x04
#define mpos2 0x03
#define rawAngle1 0x0d
#define rawAngle2 0x0c
#define angle1 0x0f
#define angle2 0x0e

static int16_t *ptrToUserVariable;
uint8_t buff[2];
int16_t rawAngle = 0;
extern I2C_HandleTypeDef hi2c1;

void startAngle(){
	uint8_t data[2];
	HAL_I2C_Mem_Read(&hi2c1, address, rawAngle2, 1, data, 2, 1000);
	HAL_I2C_Mem_Write(&hi2c1, address, zpos2, 1, data, 2, 1000);
}

void endAngle(){
	uint8_t data[2];
	HAL_I2C_Mem_Read(&hi2c1, address, rawAngle2, 1, data, 2, 1000);
	HAL_I2C_Mem_Write(&hi2c1, address, mpos2, 1, data, 2, 1000);
}

void as5600InitDefault(){
	uint8_t data1[2];
	uint8_t data2[2];
	data1[0] = 0b00001010;
	data1[1] = 0b10101010;
	data2[0] = 0b00001010;
	data2[1] = 0b01010101;
	HAL_I2C_Mem_Write(&hi2c1, address, zpos2, 1, data1 , 2, 1000);
	HAL_I2C_Mem_Write(&hi2c1, address, mpos2, 1, data2 , 2, 1000);

}

void readRawAngle(int16_t *rot){

	HAL_I2C_Mem_Read_DMA(&hi2c1, address, rawAngle2, 1, buff, 2);
	ptrToUserVariable = rot;
}

void HAL_I2C_MemRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance == I2C1)
    {
    	rawAngle = (int16_t)(buff[0]<< 8 | buff[1]);
    	*ptrToUserVariable = rawAngle;
    }
}
