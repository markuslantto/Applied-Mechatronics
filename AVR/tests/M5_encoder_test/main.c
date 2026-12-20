
#define F_CPU 1000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdint.h>

// Counts encoder signal changes
volatile uint8_t encoder_changes = 0;

// Interrupt when PC2 or PC3 changes
ISR(PCINT1_vect)
{
    encoder_changes++;
}

int main(void)
{
    // Debug LED on PD2 as output
    DDRD |= (1 << DDD2);

    // Encoder inputs: PC2 and PC3
    DDRC &= ~((1 << DDC2) | (1 << DDC3));

    // Enable internal pull-ups
    PORTC |= (1 << PORTC2) | (1 << PORTC3);

    // Enable pin change interrupts for PC2 and PC3
    PCMSK1 |= (1 << PCINT10) | (1 << PCINT11);

    // Enable interrupt group PCINT1
    PCICR |= (1 << PCIE1);

    // Enable global interrupts
    sei();

    uint8_t previous_changes = encoder_changes;

    while (1)
    {
        if (encoder_changes != previous_changes)
        {
            // Toggle debug LED when encoder changes
            PORTD ^= (1 << PORTD2);

            previous_changes = encoder_changes;
        }

        _delay_ms(50);
    }
}
