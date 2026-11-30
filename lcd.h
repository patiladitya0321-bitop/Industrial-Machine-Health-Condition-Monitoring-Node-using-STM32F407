#ifndef INC_LCD_H_
#define INC_LCD_H_

#include "stm32f4xx_hal.h"
#include <stdint.h>

#define LCD_I2C_ADDR    (0x27 << 1)

void LCD_Init(I2C_HandleTypeDef *hi2c);
void LCD_SendCmd(I2C_HandleTypeDef *hi2c, uint8_t cmd);
void LCD_SendChar(I2C_HandleTypeDef *hi2c, uint8_t data);
void LCD_PrintString(I2C_HandleTypeDef *hi2c, const char *str);
void LCD_UpdateTelemetry(I2C_HandleTypeDef *hi2c, float temp, int16_t vib_peak, uint8_t fault);

#endif /* INC_LCD_H_ */

