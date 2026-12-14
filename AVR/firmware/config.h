
#ifndef CONFIG_H
#define CONFIG_H

// AVR clock frequency
#define F_CPU 1000000UL

// Serial communication
#define BAUD 2400UL

// Calculate USART baud rate register
#define USART_UBRR ((F_CPU / (16UL * BAUD)) - 1UL)

#endif
