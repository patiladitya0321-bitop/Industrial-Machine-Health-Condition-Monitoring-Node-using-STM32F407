#include "lis3dsh.h"

#define CS_PORT     GPIOE
#define CS_PIN      GPIO_PIN_3

void LIS3DSH_Init(SPI_HandleTypeDef *hspi)
{
    uint8_t cfg[2] = {LIS3DSH_CTRL_REG4, 0x67}; /* 100 Hz ODR, X/Y/Z enabled */
    HAL_GPIO_WritePin(CS_PORT, CS_PIN, GPIO_PIN_RESET);
    HAL_SPI_Transmit(hspi, cfg, 2, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(CS_PORT, CS_PIN, GPIO_PIN_SET);
}

int16_t LIS3DSH_ReadAxis(SPI_HandleTypeDef *hspi, uint8_t reg_low)
{
    uint8_t cmd = reg_low | 0x80;
    uint8_t raw[2] = {0, 0};

    HAL_GPIO_WritePin(CS_PORT, CS_PIN, GPIO_PIN_RESET);
    HAL_SPI_Transmit(hspi, &cmd, 1, HAL_MAX_DELAY);
    HAL_SPI_Receive(hspi, raw, 2, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(CS_PORT, CS_PIN, GPIO_PIN_SET);

    return (int16_t)((raw[1] << 8) | raw[0]);
}

void LIS3DSH_ReadAll(SPI_HandleTypeDef *hspi, LIS3DSH_Data_t *data)
{
    data->x = LIS3DSH_ReadAxis(hspi, LIS3DSH_OUT_X_L);
    data->y = LIS3DSH_ReadAxis(hspi, LIS3DSH_OUT_Y_L);
    data->z = LIS3DSH_ReadAxis(hspi, LIS3DSH_OUT_Z_L);
}
