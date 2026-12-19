
#ifndef UART_H
#define UART_H

#include <stdint.h>

void USART_Init(uint16_t ubrr);
void USART_Transmit(uint8_t data);
uint8_t USART_Receive(void);

#endif
