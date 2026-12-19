
#include <avr/io.h>
#include <stdint.h>

#include "config.h"
#include "uart.h"

int main(void)
{
    // Configure debug LED as output
    DDRD |= (1 << PD2);

    // Initialize USART
    USART_Init(USART_UBRR);

    while (1)
    {
        // Receive one byte
        uint8_t serialin = USART_Receive();

        // Check received character
        if (serialin == 'a')
        {
            PORTD |= (1 << PD2);   // LED ON
        }
        else
        {
            PORTD &= ~(1 << PD2);  // LED OFF
        }
    }
}
