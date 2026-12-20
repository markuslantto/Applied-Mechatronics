
#define F_CPU 1000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

#include "uart.h"
#include "config.h"

// Counts changes from motor encoder
volatile uint8_t encoder_changes = 0;

// Interrupt when PC2 or PC3 changes
ISR(PCINT1_vect)
{
    encoder_changes++;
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

    // Enable global interrupts
    sei();

    while (1)
    {
        uint8_t pwm_command = USART_Receive();

        // Update PWM
        OCR0A = 255 - pwm_command;

        // Read encoder counter
        cli();
        uint8_t changes = encoder_changes;
        encoder_changes = 0;
        sei();

        // Send acknowledgement
        USART_Transmit('K');

        // Send encoder count
        USART_Transmit(changes);
    }
}
