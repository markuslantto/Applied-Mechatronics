
#include "config.h"
#include "uart.h"

int main(void)
{
    // Initialize USART
    USART_Init(USART_UBRR);

    while (1)
    {
        // Receive one byte from PC
        uint8_t serialin = USART_Receive();

        // Send the received byte back to PC
        USART_Transmit(serialin);
    }
}
