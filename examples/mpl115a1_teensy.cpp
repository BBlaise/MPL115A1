// Read two MPL115A1 sensors on SPI and SPI1 and print their raw pressure counts.
#include <Arduino.h>
#include <stdint.h>
#include <SPI.h>
#include "TeensySPI.h"
#include "MPL115A1.h"

int slave_select0 = 6;
int shdn0 = 7;
int slave_select1 = 2;

SPISettings spi_settings(300000, MSBFIRST, SPI_MODE0);
TeensySPI spi0(&SPI);
MPL115A1<TeensySPI*> sensor0(&spi0, &slave_select0, &shdn0);
TeensySPI spi1(&SPI1);
MPL115A1<TeensySPI*> sensor1(&spi1, &slave_select1);

// Start both SPI buses and serial output.
void setup(){
	SPI.begin();
	pinMode(slave_select0, OUTPUT);
	digitalWrite(slave_select0, HIGH);  // Keep chip select inactive between transfers.
	pinMode(shdn0, OUTPUT);
	sensor0.enable();
	SPI1.begin();  // Use the board's default SPI1 pins.
	pinMode(slave_select1, OUTPUT);
	digitalWrite(slave_select1, HIGH);  // Keep the second sensor's SHDN input high in hardware.

	Serial.begin(115200);
	delay(100);  // Let the sensors settle before the first conversion.
}

// Sample both sensors and print their counts as one tab-separated row.
void loop(){
	// Apply each bus's settings while reading its sensor.
	SPI.beginTransaction(spi_settings);
	uint16_t P_ADC0 = sensor0.readPadc(delay);
	SPI.endTransaction();

	SPI1.beginTransaction(spi_settings);
	uint16_t P_ADC1 = sensor1.readPadc(delay);
	SPI1.endTransaction();

	Serial.print(P_ADC0);
	Serial.print('\t');
	Serial.println(P_ADC1);
	delay(1000);
}
