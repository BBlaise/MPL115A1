/*
 * MPL115A1.h
 *
 *  Created on: Jun 7, 2020
 *      Author: Bryan
 */

#ifndef MPL115A1_H_
#define MPL115A1_H_

#include <stdint.h>

template <typename spiPtr> class MPL115A1 {
public:
	MPL115A1();
	MPL115A1(spiPtr p_spi_, int* p_slave_select_);
	MPL115A1(spiPtr p_spi_, int* p_slave_select_, int* p_shdn_pin_);
	virtual ~MPL115A1();

	spiPtr p_spi;		// spi object pointer
	int* p_slave_select;
	int* p_shdn_pin;
	void enable(void);
	void disable(void);
	template <typename DelayMs> uint16_t readPadc(DelayMs delayMs);
	uint16_t readTadc(void);
	bool using_shdn_pin;
private:
	uint8_t device_address;
};

template <typename spiPtr> MPL115A1<spiPtr>::MPL115A1(){
	device_address = 0b0011000;
	using_shdn_pin = false;
}

template <typename spiPtr> MPL115A1<spiPtr>::MPL115A1(spiPtr p_spi_, int* p_slave_select_){
	device_address = 0b0011000;
	p_spi = p_spi_;
	p_slave_select = p_slave_select_;
	using_shdn_pin = false;
}

template <typename spiPtr> MPL115A1<spiPtr>::MPL115A1(spiPtr p_spi_, int* p_slave_select_, int* p_shdn_pin_){
	device_address = 0b0011000;
	p_spi = p_spi_;
	p_slave_select = p_slave_select_;
	p_shdn_pin = p_shdn_pin_;
	using_shdn_pin = true;
}

template <typename spiPtr> MPL115A1<spiPtr>::~MPL115A1(){}

template <typename spiPtr> void MPL115A1<spiPtr>::enable(void){
	if(using_shdn_pin) p_spi->pinHigh(p_shdn_pin);
}

template <typename spiPtr> void MPL115A1<spiPtr>::disable(void){
	if(using_shdn_pin) p_spi->pinLow(p_shdn_pin);
}

template <typename spiPtr>
template <typename DelayMs>
uint16_t MPL115A1<spiPtr>::readPadc(DelayMs delayMs){
	uint8_t read_Padc_MSB = 0x80;
	uint8_t read_Padc_LSB = 0x82;
    uint8_t start_conversions = 0x24;

    uint8_t start[] = {start_conversions, 0x00, 0x00};
    p_spi->spiWrite(p_slave_select, start, 3);
    delayMs(10);  // Wait for the sensor conversion to finish.

    uint8_t tx_msg[] = {
        read_Padc_MSB,
        read_Padc_LSB
    };

    uint16_t result = 0;

    uint8_t rx_msg[2] = {};
    p_spi->spiAlternate(p_slave_select, tx_msg, rx_msg, 2);
    result = (rx_msg[0] << 2) | (rx_msg[1] >> 6);
    return result;
}

#endif /* MPL115A1_H_ */
