# BMP280 Sensor Library

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

A lightweight and flexible C++ library for interfacing with the Bosch BMP280 digital pressure and temperature sensor. Designed for Arduino and bare-metal AVR platforms, it supports both the standard Arduino `Wire` library and the lightweight AVR `i2cmaster` library for maximum compatibility and minimal resource usage.

## ✨ Features
- **Dual I2C Backend**: Automatically uses `Wire.h` on Arduino, or falls back to `i2cmaster.h` on AVR when compiled with `BMP280_USE_I2CMASTER`.
- **Full Sensor Control**: Supports `NORMAL`, `FORCED`, and `SLEEP` operating modes.
- **Configurable Parameters**: Adjustable temperature/pressure oversampling, IIR filter coefficients, and standby durations.
- **Accurate Compensation**: Implements official Bosch BMP280 integer-based compensation algorithms for precise temperature (°C) and pressure (Pa) readings.
- **Lightweight**: Optimized for low RAM/Flash footprint, ideal for resource-constrained microcontrollers.
- **MIT Licensed**: Free for personal and commercial use.

### PlatformIO
Add the following to your `platformio.ini`:
```ini
lib_deps = Tsukihime/BMP280
```

### Manual Installation
Download or clone the repository and place the `BMP280` folder into your Arduino `libraries/` directory.

## 🛠️ Usage
### Basic Example (Normal Mode)
```cpp
#include <BMP280.h>
BMP280 bmp;

void setup() {
  Serial.begin(115200);
  if (!bmp.begin()) {
    Serial.println("Failed to find BMP280!");
    while (1);
  }
}

void loop() {
  bmp.measure();
  float temp = bmp.getTemperature() / 100.0;   // Convert to °C
  float press = bmp.getPressurePa() / 100.0;   // Convert to hPa

  Serial.print("Temperature: "); Serial.print(temp, 2); Serial.println(" °C");
  Serial.print("Pressure: ");    Serial.print(press, 2); Serial.println(" hPa");
  delay(1000);
}
```

### Forced Mode Example (Low Power)
```cpp
#include <BMP280.h>
BMP280 bmp;

void setup() {
  Serial.begin(115200);
  if (!bmp.begin()) {
    Serial.println("Failed to find BMP280!");
    while (1);
  }
  // Configure sensor for forced mode with specific oversampling
  bmp.setSampling(MODE_FORCED, SAMPLING_X2, SAMPLING_X16, FILTER_OFF, STANDBY_MS_1);
}

void loop() {
  // Trigger a single measurement and wait for completion
  bmp.takeForcedMeasurement(MODE_FORCED, SAMPLING_X2, SAMPLING_X16);
  
  float temp = bmp.getTemperature() / 100.0;
  float press = bmp.getPressurePa() / 100.0;

  Serial.print("Temperature: "); Serial.print(temp, 2); Serial.println(" °C");
  Serial.print("Pressure: ");    Serial.print(press, 2); Serial.println(" hPa");
  delay(1000);
}
```

## 📖 API Reference
### Constructor
```cpp
BMP280(uint8_t address = 0x76);
```
Creates a BMP280 instance. Default I2C address is `0x76`. Can be changed to `0x77` if the SDO pin is tied high.

### Initialization
```cpp
bool begin();
bool begin(uint8_t address);
```
Initializes I2C communication, verifies sensor ID (`0x58`), and reads calibration coefficients. Returns `true` on success.

### Configuration
```cpp
void setSampling(uint8_t mode, uint8_t tempSampling, uint8_t pressSampling, uint8_t filter, uint8_t duration);
```
Configures the sensor's operating mode and sampling parameters. Use the library constants:
- **Modes**: `MODE_SLEEP`, `MODE_FORCED`, `MODE_NORMAL`
- **Oversampling**: `SAMPLING_NONE`, `SAMPLING_X1` ... `SAMPLING_X16`
- **Filters**: `FILTER_OFF`, `FILTER_X2` ... `FILTER_X16`
- **Standby**: `STANDBY_MS_1`, `STANDBY_MS_63` ... `STANDBY_MS_4000`

### Measurement
```cpp
void measure();
void takeForcedMeasurement(uint8_t mode, uint8_t tempSampling, uint8_t pressSampling);
```
- `measure()`: Reads raw data from registers and applies compensation. Best used in `MODE_NORMAL`.
- `takeForcedMeasurement()`: Triggers a single measurement in forced mode, polls the status register until complete, then updates internal values.

### Data Retrieval
```cpp
int32_t getTemperature() const;  // Returns temperature in 0.01°C (e.g., 2550 = 25.50°C)
uint32_t getPressurePa() const;  // Returns pressure in Pascals (e.g., 101325 = 1013.25 hPa)
```

## 🔌 Hardware & Platform Support
- **Microcontrollers**: Arduino (AVR, SAM, ESP32, etc.), Plain AVR
- **Communication**: I2C (2-wire)
- **Sensor**: Bosch BMP280
- **I2C Backend**: Auto-selects `Wire.h` for Arduino environments. Define `BMP280_USE_I2CMASTER` before including the header to use the bare-metal `i2cmaster` library.

## 📄 License
This library is released under the [MIT License](LICENSE). You are free to use, modify, and distribute it for personal and commercial projects.

## 👤 Author
**Tsukihime** - [GitHub](https://github.com/Tsukihime)
