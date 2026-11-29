# Industrial Machine Health & Condition Monitoring Node (STM32F407)

A real-time embedded predictive maintenance and condition-monitoring system built on the **STM32F407VGT6 (ARM Cortex-M4)** microcontroller using bare-metal register-level Embedded C.

---

## 1. System Architecture & Mounting Strategy

To capture accurate mechanical fault signatures, the STM32F407 sensor node is rigidly mounted directly onto the **drive-end bearing housing** of a rotating industrial motor/pump:
* **Vibration Sensing (SPI):** Uses the onboard **LIS3DSH 3-axis MEMS accelerometer** aligned with radial (X, Y) and axial (Z) shaft axes to detect bearing wear, rotor imbalance, and misalignment.
* **Thermal & Load Monitoring (ADC):** Samples an **LM35 precision temperature sensor** mounted on the stator casing via 12-bit ADC (`PA1`) to detect winding overheating.
* **Local UI & Fault Alerts (I2C + PWM + EXTI):** Displays live temperature and peak vibration on a **16x2 I2C LCD**, triggers a **TIM4 PWM buzzer** and fault LED (`PD14`) upon threshold violation, and supports instant hardware emergency shutdown via **GPIO External Interrupt (`EXTI0`)**.
* **Serial Telemetry (UART):** Streams real-time status and fault logs over **USART2 (115200 baud)** to a host PC console.

---

## 2. Pinout & Peripheral Mapping

| Peripheral | STM32F407 Pins | Function |
| :--- | :--- | :--- |
| **SPI1** | `PA5` (SCK), `PA6` (MISO), `PA7` (MOSI), `PE3` (CS) | LIS3DSH 3-Axis Accelerometer |
| **ADC1 (Ch 1)** | `PA1` | LM35 Stator Temperature Sensor |
| **I2C1** | `PB6` (SCL), `PB7` (SDA) | 16x2 Alphanumeric LCD (PCF8574) |
| **TIM4 (Ch 4)** | `PD15` | PWM Piezo Fault Alarm |
| **EXTI0** | `PA0` | Hardware Emergency Fault Trigger |
| **GPIO Output** | `PD12` (Green LED), `PD14` (Red LED) | Normal / Fault Status Indicators |
| **USART2** | `PA2` (TX), `PA3` (RX) | Diagnostic Serial Telemetry |

---

## 3. Build & Flash (Ubuntu Linux / ARM GCC)

```bash
arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -O2 Src/main.c -o condition_monitor.elf
st-flash write condition_monitor.bin 0x8000000
