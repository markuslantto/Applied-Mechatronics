
#define F_CPU 1000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

#include "uart.h"
#include "config.h"

// Counts changes from motor encoder
volatile uint16_t encoder_period_ticks = 0;
volatile uint8_t new_period_available = 0;
volatile uint8_t have_previous_edge = 0;

// Interrupt when PC2 or PC3 changes (the encoder signals from motor, i.e when motor is spinning)
ISR(PCINT1_vect)
{
    uint16_t elapsed_ticks = TCNT1;

    if (TIFR1 & (1 << TOV1))
    {
        // Timer overflowed: no recent encoder edge
        TIFR1 = (1 << TOV1);
        have_previous_edge = 1;
        new_period_available = 0;
    }
    else if (have_previous_edge)
    {
        // Save time between encoder changes
        encoder_period_ticks = elapsed_ticks;
        new_period_available = 1;
    }
    else
    {
        // First encoder change: establish starting point
        have_previous_edge = 1;
    }

    // Restart Timer1 for the next measurement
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
        cli();

        // Variables for the measurement
        uint16_t period_ticks = 0;
        uint8_t status = 'W';

        if (TIFR1 & (1 << TOV1))
        {
            // Motor has stopped or is too slow
            status = 'Z';
            new_period_available = 0;
        }
        else if (new_period_available)
        {
            period_ticks = encoder_period_ticks;
            new_period_available = 0;
            status = 'K';
        }

        sei();

        // Calculate RPM with one decimal
        uint16_t rpm_x10 = 0;

        if (status == 'K' && period_ticks > 0)
        {
            rpm_x10 = (uint16_t)(781250UL / period_ticks);
        }

        // Send status and RPM to PC
        USART_Transmit(status);
        USART_Transmit((uint8_t)(rpm_x10 & 0xFF));
        USART_Transmit((uint8_t)(rpm_x10 >> 8));    
        }
        }
