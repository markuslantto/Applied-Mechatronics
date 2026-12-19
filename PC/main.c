
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/types.h>
#include <termios.h>

#include "serialport.h"

int main(void)
{
    int serial_port;
    uint8_t sent = 60;
    uint8_t received = 0;

    // Initialize serial port
    serial_port = serial_init("/dev/ttyS0", 0); //corresponds to COM1

    // Configure receive timeout (needed to fix receiver problem from earlier)
    struct termios options;
    tcgetattr(serial_port, &options);
    options.c_cc[VMIN] = 0;
    options.c_cc[VTIME] = 20;
    tcsetattr(serial_port, TCSANOW, &options);

    // Send speed command
    printf("Sending speed command: %u rpm\n", (unsigned int)sent);
    write(serial_port, &sent, 1);

    // Wait for AVR response
    ssize_t n = read(serial_port, &received, 1);

    // Interpret response
    if (n == 1)
    {
        if (received == 'K')
        {
            printf("AVR accepted the command!\n");
        }
        else if (received == 'E')
        {
            printf("AVR rejected the command!\n");
        }
        else
        {
            printf("Unknown response: %u\n", (unsigned int)received);
        }
    }
    else
    {
        printf("No response from AVR.\n");
    }

    // Close serial port
    serial_cleanup(serial_port);

    return 0;
}
