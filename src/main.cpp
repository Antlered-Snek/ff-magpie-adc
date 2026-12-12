#include <Arduino.h>
#include "variables.h"
#include "functions.h"
// #include <I2CTinyBB.h>
// #include "i2c_slave.h"

void setup() {
	// Initialize Timer0 in CTC Mode 
	TCNT0  = 0;
	OCR0A  = 93;                            // Compare Match Register with 10ms period
	TCCR0A = (1 << WGM01);                  // CTC mode
	TCCR0B = (1 << CS02) | (1 << CS00);     // 1024 prescaler
	TIMSK0 = (1 << OCIE0A);                 // Enable timer compare interrupt
	TIFR0  = (1 << OCF0A);                  // Enable Output Compare A Match Flag

	// Initialize ADC
	ADMUX  = 0;    // Use VCC as the ADC reference
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);	// Enable ADC and set prescaler to 128 (9.6MHz / 128 = 75kHz)
	DIDR0  = (1 << ADC3D) | (1 << ADC2D);	// Disable digital input for better ADC precision

	// Digital Output
	DDRB = (1 << SEND_PIN);
	PORTB |= (1 << SEND_PIN);	// UART idle state

	// One-shot cold-boot pulse on SEND_PIN right after pin is configured
	PORTB &= ~(1 << SEND_PIN);	// Pull LOW
	_delay_ms(2);
	PORTB |= (1 << SEND_PIN);	// Return to UART idle (HIGH)

	sei();	// Enable interrupts
}

void first_reading() {
	// Reading ADC
	uint16_t raw1 = adc_read(BATT_1S_PIN);
	uint16_t raw2 = adc_read(BATT_2S_PIN);
	
	raw1_readings.insert_values(raw1);
	raw2_readings.insert_values(raw2);

}

int main() {
	// Capture reset cause immediately at entry, then clear MCUSR
	boot_mcusr = MCUSR;
	MCUSR = 0;

	setup();
	first_reading();

	while (true) {
		// Reading ADC
		uint16_t raw1 = adc_read(BATT_1S_PIN);
		uint16_t raw2 = adc_read(BATT_2S_PIN);

		// Moving Average Filter
		raw1 = raw1_readings.update_filter(raw1);
		raw2 = raw2_readings.update_filter(raw2);
		
		// Calculate Voltage from raw values
		batt_volts.cell1_mv = raw_to_millivolts(raw1, CELL1_MV_PER_COUNT_X1024);
		batt_volts.cell2_mv = raw_to_millivolts(raw2, PACK_MV_PER_COUNT_X1024) - batt_volts.cell1_mv;
		
		// Atomically consume the send request so a timer interrupt cannot be
		// overwritten while the serial packet is being sent.
		uint8_t interrupt_state = SREG;
		cli();
		bool should_send = initiate_data_send;
		initiate_data_send = false;
		SREG = interrupt_state;

		// Send Data
		if (should_send) {
			send_battery_voltage(batt_volts.cell1_mv, batt_volts.cell2_mv);
		}

		_delay_ms(20);
	}
}


ISR(TIM0_COMPA_vect) {
    tick_counter++;
    if (tick_counter >= 50) { // Fires every 500ms for 10ms tick setup
		initiate_data_send = true;
		tick_counter = 0;
    }
}