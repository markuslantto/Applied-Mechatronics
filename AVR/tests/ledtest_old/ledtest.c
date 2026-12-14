#define F_CPU 1000000UL // Standard intern klocka på ATmega88 (1 MHz)
#include <avr/io.h>
#include <util/delay.h>

int main(void) {
    DDRD |= (1 << PD2);      // Gör PD2 (debug1) till utgång

    while (1) {
        PORTD |= (1 << PD2);  // Tänd debug1
        _delay_ms(500);       // Vänta 0,5 sekunder

        PORTD &= ~(1 << PD2); // Släck debug1
        _delay_ms(500);       // Vänta 0,5 sekunder
    }
}