#include "functions.h"
#include "variables.h"

#include <Arduino.h>



// ADC Functions
uint16_t adc_read(uint8_t channel) {
	// Select ADC channel (0-7), clearing the old MUX bits and setting new ones
    ADMUX = (ADMUX & 0xF8) | (channel & 0x07);
    
    // Optional Dummy conversion if you have an external 100nF capacitor
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC));
    
    // Real conversion
    ADCSRA |= (1 << ADSC);          // Start Conversion
    while (ADCSRA & (1 << ADSC));   // Wait until conversion is finished
    
    return ADC;                     // ADC Macro simplifies reading the ADC
}


// Battery Functions
uint16_t raw_to_millivolts(uint16_t raw, uint16_t mv_per_count_x1024) {
	return (static_cast<uint32_t>(raw) * mv_per_count_x1024 + 512) >> 10;
}


// Serial Communication Functions
void send_byte(uint8_t b) {
	// Start bit (LOW)
	writeLOW(SEND_PIN);
	_delay_us(BIT_DELAY);

	// 8 Data bits (LSB first)
	// for (int i = 0; i < 8; i++) {
	// 	if (b & (1 << i))	{ writeHIGH(SEND_PIN); }
	// 	else 				{ writeLOW(SEND_PIN);  }
	// 	_delay_us(BIT_DELAY);
	// }
	// for (uint8_t i = 0; i < 8; i++) {
    //     if (b & 1) { 
    //         writeHIGH(SEND_PIN); 
    //     } else { 
    //         writeLOW(SEND_PIN);  
    //     }
    //     _delay_us(BIT_DELAY);
    //     b >>= 1; // Shift right to bring the next bit into position 0
    // }
	for (uint8_t chunk = 0; chunk < 2; chunk++) {
        if (b & 1) { writeHIGH(SEND_PIN); } else { writeLOW(SEND_PIN); }
        _delay_us(BIT_DELAY);
        b >>= 1;

        if (b & 1) { writeHIGH(SEND_PIN); } else { writeLOW(SEND_PIN); }
        _delay_us(BIT_DELAY);
        b >>= 1;

        if (b & 1) { writeHIGH(SEND_PIN); } else { writeLOW(SEND_PIN); }
        _delay_us(BIT_DELAY);
        b >>= 1;

        if (b & 1) { writeHIGH(SEND_PIN); } else { writeLOW(SEND_PIN); }
        _delay_us(BIT_DELAY);
        b >>= 1;
    }
	

	// Stop bit (HIGH)
	writeHIGH(SEND_PIN);
	_delay_us(BIT_DELAY);
}

void send_battery_voltage(int16_t cell1, int16_t cell2) {
	cli();	// Disable interrupts
	// Send sync header
	send_byte(0xAA);
	send_byte(0x55);

	// Send Cell 1 (split into 2 bytes)
	send_byte(cell1 & 0xFF);          // Low byte
	send_byte((cell1 >> 8) & 0xFF);   // High byte

	// Send Cell 2 (split into 2 bytes)
	send_byte(cell2 & 0xFF);          // Low byte
	send_byte((cell2 >> 8) & 0xFF);   // High byte
	sei();	// Re-enable interrupts
}

