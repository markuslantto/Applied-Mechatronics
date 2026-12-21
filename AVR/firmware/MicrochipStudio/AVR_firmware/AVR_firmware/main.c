
#define F_CPU 1000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

#include "uart.h"
#include "config.h"

// Counts changes from motor encoder
volatile uint32_t interval_sum_ticks = 0;
volatile uint32_t measured_sum_ticks = 0;

volatile uint8_t intervals_count = 0;
volatile uint8_t measurement_ready = 0;
volatile uint8_t have_previous_edge = 0;

volatile uint16_t debug_interval_count = 0;

volatile uint16_t min_interval_ticks = 65535;
volatile uint16_t max_interval_ticks = 0;

volatile uint16_t measured_min_ticks = 0;
volatile uint16_t measured_max_ticks = 0;

// Interrupt when PC2 or PC3 changes (the encoder signals from motor, i.e when motor is spinning)
ISR(PCINT1_vect)
{
	uint16_t elapsed_ticks = TCNT1;

	if (TIFR1 & (1 << TOV1))
	{
		// Timer overflowed
		TIFR1 = (1 << TOV1);

		interval_sum_ticks = 0;
		intervals_count = 0;
		measurement_ready = 0;
		have_previous_edge = 1;

		// Reset min/max statistics
		min_interval_ticks = 65535;
		max_interval_ticks = 0;
	}
	else if (have_previous_edge)
	{
		// Add time between encoder changes
		if (elapsed_ticks >= 400 && elapsed_ticks <= 15625)
		{
			interval_sum_ticks += elapsed_ticks;
			intervals_count++;
			debug_interval_count++;

			// Find smallest accepted interval
			if (elapsed_ticks < min_interval_ticks)
			{
				min_interval_ticks = elapsed_ticks;
			}

			// Find largest accepted interval
			if (elapsed_ticks > max_interval_ticks)
			{
				max_interval_ticks = elapsed_ticks;
			}
		}

		// Calculate after 64 accepted intervals
		if (intervals_count >= 64)
		{
			measured_sum_ticks = interval_sum_ticks;
			measured_min_ticks = min_interval_ticks;
			measured_max_ticks = max_interval_ticks;

			measurement_ready = 1;

			interval_sum_ticks = 0;
			intervals_count = 0;

			min_interval_ticks = 65535;
			max_interval_ticks = 0;
		}
	}
	else
	{
		// First encoder change
		have_previous_edge = 1;
	}

	// Restart Timer1
	TCNT1 = 0;
}
int main(void)
{
	// Initialize UART
	USART_Init(USART_UBRR);

	// PD6 as PWM output
	DDRD |= (1 << DDD6);

	// Configure Timer0 Fast PWM
	TCCR0A = (1 << COM0A1) |
	(1 << WGM01) |
	(1 << WGM00);

	TCCR0B = (1 << CS01);

	// Start with motor off
	OCR0A = 255;

	// Motor encoder inputs: PC2 and PC3
	DDRC &= ~((1 << DDC2) | (1 << DDC3));
	PORTC |= (1 << PORTC2) | (1 << PORTC3);

	// Enable interrupts for PC2 and PC3
	PCMSK1 |= (1 << PCINT10) | (1 << PCINT11);
	PCICR |= (1 << PCIE1);

	// Initialize Timer1 in normal mode
	TCCR1A = 0; //normal timer-function
	TCCR1B = 0; //resets timer settings
	TCNT1 = 0; //starts the count from 0

	// Clear Timer1 overflow flag
	TIFR1 = (1 << TOV1);

	// Start Timer1 with prescaler 8
	TCCR1B = (1 << CS11);

	// Enable global interrupts
	sei();

	while (1)
	{
		// Receive PWM command from PC
		uint8_t pwm_command = USART_Receive();

		// Update motor PWM
		OCR0A = 255 - pwm_command;

		// Read encoder measurement
		uint32_t total_ticks = 0;
uint16_t min_ticks = 0;
uint16_t max_ticks = 0;
		uint8_t got_measurement = 0;
		uint8_t status = 'W';

		cli();

		if (measurement_ready)
		{
			total_ticks = measured_sum_ticks;
			
    min_ticks = measured_min_ticks;
    max_ticks = measured_max_ticks;

			
			measurement_ready = 0;
			got_measurement = 1;
			status = 'K'; // measurement available
		}

		sei();

		// Calculate RPM with one decimal
		uint16_t rpm_x10 = 0;

		if (got_measurement && total_ticks > 0)
		{
			rpm_x10 = (uint16_t)
			((50000000UL + total_ticks / 2) / total_ticks);
		}
		// Send status and RPM to PC
USART_Transmit(status);

USART_Transmit((uint8_t)(rpm_x10 & 0xFF));
USART_Transmit((uint8_t)(rpm_x10 >> 8));

USART_Transmit((uint8_t)(total_ticks & 0xFF));
USART_Transmit((uint8_t)(total_ticks >> 8));
USART_Transmit((uint8_t)(total_ticks >> 16));
USART_Transmit((uint8_t)(total_ticks >> 24));

USART_Transmit((uint8_t)(min_ticks & 0xFF));
USART_Transmit((uint8_t)(min_ticks >> 8));

USART_Transmit((uint8_t)(max_ticks & 0xFF));
USART_Transmit((uint8_t)(max_ticks >> 8));

	}
}
