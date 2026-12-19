#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include "serialport.h"
#include <termios.h>

int main(void)
{
    int sp;
    uint8_t received;

    sp = serial_init("/dev/ttyS0", 0);

    struct termios options;

    tcgetattr(sp, &options);

    options.c_cc[VMIN] = 0;
    options.c_cc[VTIME] = 20;

    tcsetattr(sp, TCSANOW, &options);

    printf("Waiting for data from AVR...\n");

    ssize_t n = read(sp, &received, 1);

    if (n == 1)
    {
        printf("Received: %c\n", received);
    }
    else if (n == 0)
    {
        printf("Timeout!\n");
    }
    else
    {
        perror("Read failed");
    }

    serial_cleanup(sp);

    return 0;
}