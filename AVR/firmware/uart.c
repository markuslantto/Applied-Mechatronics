
#include <avr/io.h>
#include "uart.h"

void USART_Init(uint16_t ubrr)
{
    // Set baud rate
    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)ubrr;

    // Enable receiver and transmitter
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);

    // Configure 8 data bits, no parity, 1 stop bit
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void USART_Transmit(uint8_t data)
{
    // Wait until transmit buffer is empty
    while (!(UCSR0A & (1 << UDRE0)))
    {
    }

    // Send data
    UDR0 = data;
}

uint8_t USART_Receive(void)
{
    // Wait until data has been received
    while (!(UCSR0A & (1 << RXC0)))
    {
    }

    // Return received data
    return UDR0;
}
