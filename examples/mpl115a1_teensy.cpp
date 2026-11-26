#include <Arduino.h>

// C/C++ Libraries
#include <stdint.h>

// Default Arduino Libraries
#include "SPI.h"

// Custom Libraries
#include "bitwise.h"
#include "TeensySPI.h"
#include "MPL115A1.h"

// Function Prototypes
void timer0ISR(void);

// Pin Assignments
int slave_select0 = 6;
int shdn0 = 7;
int sck1 = 32;
int mosi1 = 1;
int miso1 = 0;
int slave_select1 = 2;

// Objects
IntervalTimer timer0;
uint32_t timer0_period = 1000;		// timer period [ms]
SPISettings spi0_settings(300000, MSBFIRST, SPI_MODE0);
TeensySPI spi0(&SPI);
MPL115A1 <TeensySPI*> sensor0(&spi0, &slave_select0, &shdn0);
SPISettings spi1_settings(300000, MSBFIRST, SPI_MODE0);
TeensySPI spi1(&SPI1);
MPL115A1 <TeensySPI*> sensor1(&spi1, &slave_select1);

// Global Variables
uint16_t P_ADC0 = 0;
uint16_t P_ADC1 = 0;

void setup(){
	SPI.begin();
	SPI.beginTransaction(spi0_settings);
	SPI.endTransaction();

	pinMode(slave_select0, OUTPUT);
	digitalWrite(slave_select0, HIGH);
	pinMode(shdn0, OUTPUT);
	sensor0.enable();					// set shdn pin high

	SPI1.setSCK(sck1);
	SPI1.setMOSI(mosi1);
	SPI1.setMISO(miso1);
	SPI1.begin();
	SPI1.beginTransaction(spi1_settings);
	SPI1.endTransaction();

	pinMode(slave_select1, OUTPUT);
	digitalWrite(slave_select1, HIGH);
	sensor1.using_shdn_pin = false;

	Serial.begin(115200);
	delay(100);

	timer0.begin(timer0ISR, timer0_period*1000);  // start program/timer ISR
}

void loop(){}

void timer0ISR(void){
	P_ADC0 = sensor0.readPadc(delay);
	Serial.print(P_ADC0);
	Serial.print('\t');

	P_ADC1 = sensor1.readPadc(delay);
	Serial.println(P_ADC1);
}
