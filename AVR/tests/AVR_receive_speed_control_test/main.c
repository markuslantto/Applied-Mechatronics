
#include "config.h"

#include <avr/io.h>
#include <stdint.h>

#include "uart.h"

int main(void)
{
    // Initialize USART
    USART_Init(USART_UBRR);

    while (1)
    {
        // Receive speed command from PC
        uint8_t speed_command = USART_Receive();

        // Check if speed is within valid range
        if (speed_command >= 5 && speed_command <= 120)
        {
            // Command accepted
            USART_Transmit('K');
        }
        else
        {
            // Command rejected
            USART_Transmit('E');
        }
    }
}
