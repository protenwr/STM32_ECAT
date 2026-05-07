/*
 * mt6835.h
 *
 *  Created on: Jul 6, 2025
 *      Author: WIN10
 */

#ifndef SRC_MT6835_H_
#define SRC_MT6835_H_

#include "stm32h7xx_hal.h"

#define MT6835_SPI        hspi1  // CubeMX에서 설정한 SPI 핸들
#define MT6835_CS_GPIO    GPIOB
#define MT6835_CS_PIN     GPIO_PIN_12

uint16_t MT6835_ReadAngle(void);
float MT6835_ReadAngleDegree(void);

#endif /* SRC_MT6835_H_ */


//A99Z MT6835
