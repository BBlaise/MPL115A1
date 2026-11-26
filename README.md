# MPL115A1

Header-only C++ SPI driver for reading raw 10-bit pressure ADC counts from the MPL115A1. The driver handles the sensor commands and byte decoding. A board-specific SPI object handles the transfers and chip select.

## Install

Add [MPL115A1.h](src/MPL115A1.h) to your project's include path. For the examples, install [TeensySPI](https://github.com/BBlaise/TeensySPI) with the Teensy Arduino core or [MSP432SPI](https://github.com/BBlaise/MSP432SPI) with TI MSP432 DriverLib and device headers.

## Usage

After configuring the SPI bus and chip-select GPIO, construct a sensor with the bus and chip-select pointers. For example, on Teensy:

```cpp
MPL115A1<TeensySPI*> sensor(&spi0, &slave_select);
uint16_t P_ADC = sensor.readPadc(delay);
```

Keep SHDN high for normal operation. `readPadc()` uses the supplied millisecond delay function between starting the conversion and reading the raw count.

## Examples

- [Teensy](examples/mpl115a1_teensy.cpp) reads two sensors on separate SPI buses and prints their raw counts over Serial.
- [MSP432](examples/mpl115a1_MSP432.cpp) reads one sensor on eUSCI_B0 and stores the raw count in `P_ADC` for debugger inspection.
