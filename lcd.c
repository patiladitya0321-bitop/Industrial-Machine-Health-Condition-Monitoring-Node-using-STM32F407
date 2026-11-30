#include "lcd.h"
#include <stdio.h>

static void LCD_WriteNibble(I2C_HandleTypeDef *hi2c, uint8_t nibble, uint8_t rs)
{
    uint8_t base = (nibble & 0xF0) | rs | 0x08; /* Backlight ON (0x08) */
    uint8_t pkt[2] = { (uint8_t)(base | 0x04), base };
    HAL_I2C_Master_Transmit(hi2c, LCD_I2C_ADDR, pkt, 2, 10);
}

void LCD_SendCmd(I2C_HandleTypeDef *hi2c, uint8_t cmd)
{
    LCD_WriteNibble(hi2c, cmd & 0xF0, 0x00);
    LCD_WriteNibble(hi2c, (cmd << 4) & 0xF0, 0x00);
}

void LCD_SendChar(I2C_HandleTypeDef *hi2c, uint8_t data)
{
    LCD_WriteNibble(hi2c, data & 0xF0, 0x01);
    LCD_WriteNibble(hi2c, (data << 4) & 0xF0, 0x01);
}

void LCD_Init(I2C_HandleTypeDef *hi2c)
{
    HAL_Delay(50);
    LCD_WriteNibble(hi2c, 0x30, 0x00); HAL_Delay(5);
    LCD_WriteNibble(hi2c, 0x30, 0x00); HAL_Delay(1);
    LCD_WriteNibble(hi2c, 0x30, 0x00);
    LCD_WriteNibble(hi2c, 0x20, 0x00);

    LCD_SendCmd(hi2c, 0x28); /* 4-bit, 2-line */
    LCD_SendCmd(hi2c, 0x0C); /* Display ON, Cursor OFF */
    LCD_SendCmd(hi2c, 0x06); /* Auto-increment cursor */
    LCD_SendCmd(hi2c, 0x01); /* Clear display */
    HAL_Delay(2);
}

void LCD_PrintString(I2C_HandleTypeDef *hi2c, const char *str)
{
    while (*str)
    {
        LCD_SendChar(hi2c, (uint8_t)(*str++));
    }
}

void LCD_UpdateTelemetry(I2C_HandleTypeDef *hi2c, float temp, int16_t vib_peak, uint8_t fault)
{
    char line1[17], line2[17];
    snprintf(line1, sizeof(line1), "T:%4.1fC V:%-6d", temp, vib_peak);
    snprintf(line2, sizeof(line2), "STATE: %-9s", fault ? "FAULT!" : "NORMAL");

    LCD_SendCmd(hi2c, 0x80);
    LCD_PrintString(hi2c, line1);
    LCD_SendCmd(hi2c, 0xC0);
    LCD_PrintString(hi2c, line2);
}
