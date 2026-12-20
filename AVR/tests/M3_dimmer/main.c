#define F_CPU 1000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

#include "uart.h"
#include "config.h"
#define STEP 15   // Hur mycket ljusstyrkan ändras per klick (0–255)

void send_duty(uint8_t value)
{
    USART_Transmit('D');
    USART_Transmit('u');
    USART_Transmit('t');
    USART_Transmit('y');
    USART_Transmit(':');
    USART_Transmit(' ');

    USART_Transmit('0' + value / 100);
    USART_Transmit('0' + (value / 10) % 10);
    USART_Transmit('0' + value % 10);

    USART_Transmit('\r');
    USART_Transmit('\n');
}

int main(void) {

    USART_Init(USART_UBRR);
    // 1. Ställ in PD6 (OC0A, ben 12) som utgång för Fast PWM
    DDRD |= (1 << DDD6);
    TCCR0A = (1 << COM0A1) | (1 << WGM01) | (1 << WGM00); // Fast PWM, icke-inverterande
    TCCR0B = (1 << CS01);                                 // Prescaler = 8 (~488 Hz)
    DDRD |= (1 << DDD2); // Debug LED

    // 2. Ställ in PC2 och PC3 som ingångar med interna pull-ups för encodern
    DDRC &= ~((1 << DDC2) | (1 << DDC3));
    PORTC |= (1 << PORTC2) | (1 << PORTC3);

    int16_t duty = 128; // Starta på 50 % ljusstyrka (128 av 255)
    OCR0A = (uint8_t)duty;
    send_duty((uint8_t)duty);

    uint8_t last_a = (PINC & (1 << PINC2)) ? 1 : 0;

    while (1) {
        uint8_t a = (PINC & (1 << PINC2)) ? 1 : 0;
        uint8_t b = (PINC & (1 << PINC3)) ? 1 : 0;

        // Reagera när kanal A går från hög (1) till låg (0)
        if (last_a == 1 && a == 0) {
            if (b == 1) {
                duty += STEP; // Medurs -> öka ljusstyrkan
            } else {
                duty -= STEP; // Moturs -> minska ljusstyrkan
            }

            // Håll värdet inom 0–255 så det inte slår runt
            if (duty > 255) duty = 255;
            if (duty < 0)   duty = 0;

            OCR0A = (uint8_t)duty; // Uppdatera PWM-signalen
            send_duty((uint8_t)duty);
            PORTD ^= (1 << PORTD2); // Toggle debug LED

        }

        last_a = a;
        _delay_ms(2); // Enkel avstudsning mot kontaktstuds (chattering)
    }
}