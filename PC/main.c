
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/types.h>
#include "serialport.h"

int main(void)
{
    int sp;
    uint8_t sent = 'a';
    uint8_t received = 0;

    // Initialize serial port
    sp = serial_init("/dev/ttyS0", 0);

    // Send one byte
    write(sp, &sent, 1);

    // Receive one byte
    ssize_t n = read(sp, &received, 1);

    if (n == 1)
    {
        printf("Received: %c\n", received);

        if (received == sent)
            printf("Echo successful!\n");
        else
            printf("Echo failed!\n");
    }
    else
    {
        printf("No response from AVR.\n");
    }

    // Close serial port
    serial_cleanup(sp);

    return 0;
}
