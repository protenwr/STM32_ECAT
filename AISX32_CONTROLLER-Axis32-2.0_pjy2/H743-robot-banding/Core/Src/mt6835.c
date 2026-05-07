#include "mt6835.h"

extern SPI_HandleTypeDef MT6835_SPI;

void MT6835_CS_Low(void) {
    HAL_GPIO_WritePin(MT6835_CS_GPIO, MT6835_CS_PIN, GPIO_PIN_RESET);
}

void MT6835_CS_High(void) {
    HAL_GPIO_WritePin(MT6835_CS_GPIO, MT6835_CS_PIN, GPIO_PIN_SET);
}

uint16_t MT6835_ReadAngle(void) {
    uint8_t tx[2] = {0x00, 0x00};
    uint8_t rx[2] = {0};

    MT6835_CS_Low();
    HAL_SPI_TransmitReceive(&MT6835_SPI, tx, rx, 2, HAL_MAX_DELAY);
    MT6835_CS_High();

    uint16_t raw = ((rx[0] << 8) | rx[1]) & 0x3FFF;  // 14bit angle
    return raw;
}

float MT6835_ReadAngleDegree(void) {
    uint16_t angle = MT6835_ReadAngle();
    return (angle * 360.0f) / 16384.0f;
}
