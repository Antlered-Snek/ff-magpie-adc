#pragma once

#include "MovingAverage.h"
#include <Arduino.h>

#define F_CPU 9600000UL
#define writeHIGH(pin)	PORTB|= (1<<pin)
#define writeLOW(pin)	PORTB&=~(1<<pin) 

// Constants
const int BATT_1S_PIN	= A2;
const int BATT_2S_PIN	= A3;
const int SEND_PIN		= PB1;
const int BIT_DELAY = 104;		// 9600 Baud => 104us/bit
// Set these to the measured resistor values in ohms (top: supply to ADC, bottom: ADC to GND).
constexpr uint32_t CELL1_DIVIDER_TOP_OHMS = 46500UL;
constexpr uint32_t CELL1_DIVIDER_BOTTOM_OHMS = 87500UL;
constexpr uint32_t PACK_DIVIDER_TOP_OHMS = 97500UL;
constexpr uint32_t PACK_DIVIDER_BOTTOM_OHMS = 43700UL;
// The scale factor assumes the ADC reference (VCC) is 3.3 V.
constexpr uint16_t CELL1_MV_PER_COUNT_X1024 =
	(3300ULL * (CELL1_DIVIDER_TOP_OHMS + CELL1_DIVIDER_BOTTOM_OHMS) * 1024
		+ 1023ULL * CELL1_DIVIDER_BOTTOM_OHMS / 2)
	/ (1023ULL * CELL1_DIVIDER_BOTTOM_OHMS);
constexpr uint16_t PACK_MV_PER_COUNT_X1024 =
	(3300ULL * (PACK_DIVIDER_TOP_OHMS + PACK_DIVIDER_BOTTOM_OHMS) * 1024
		+ 1023ULL * PACK_DIVIDER_BOTTOM_OHMS / 2)
	/ (1023ULL * PACK_DIVIDER_BOTTOM_OHMS);

// Objects
typedef struct {
	uint16_t cell1_mv;
	uint16_t cell2_mv;
} Battery_Voltage;

extern Battery_Voltage batt_volts;

extern Moving_Average_uint16_5 raw1_readings;
extern Moving_Average_uint16_5 raw2_readings;

// Other
extern volatile uint8_t tick_counter;
extern volatile bool initiate_data_send;

// extern int16_t raw1_readings[5];
// extern int16_t raw2_readings[5];