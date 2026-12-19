
#include "config.h"
#include <avr/io.h>
#include <util/delay.h>
#include "uart.h"

int main(void)
{
    // Initialize USART
    USART_Init(USART_UBRR);

    // Character to transmit
    uint8_t serialout = 'a';

    while (1)
    {
        // Send character to PC
        USART_Transmit(serialout);

        // Wait one second
        _delay_ms(1000);
    }
}
