
#ifndef INC_LIS3DSH_H_
#define INC_LIS3DSH_H_

#include "stm32f4xx_hal.h"
#include <stdint.h>

#define LIS3DSH_CTRL_REG4   0x20
#define LIS3DSH_OUT_X_L     0x28
#define LIS3DSH_OUT_Y_L     0x2A
#define LIS3DSH_OUT_Z_L     0x2C

typedef struct {
    int16_t x;
    int16_t y;
    int16_t z;
} LIS3DSH_Data_t;

void LIS3DSH_Init(SPI_HandleTypeDef *hspi);
int16_t LIS3DSH_ReadAxis(SPI_HandleTypeDef *hspi, uint8_t reg_low);
void LIS3DSH_ReadAll(SPI_HandleTypeDef *hspi, LIS3DSH_Data_t *data);

#endif /* INC_LIS3DSH_H_ */

