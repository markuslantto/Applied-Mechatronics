
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/types.h>
#include <termios.h>

#include "serialport.h"

int main(void)
{
    int serial_port;
    uint8_t pwm_command = 60;

    uint8_t response = 0;
    uint8_t changes = 0;

    // Initialize serial port
    serial_port = serial_init("/dev/ttyS0", 0);

    // Configure receive timeout
    struct termios options;
    tcgetattr(serial_port, &options);
    options.c_cc[VMIN] = 0;
    options.c_cc[VTIME] = 20;
    tcsetattr(serial_port, TCSANOW, &options);

    while (1)
    {
        // Send PWM command to AVR
        printf("Sending PWM command: %u\n",
               (unsigned int)pwm_command);

        write(serial_port, &pwm_command, 1);

        // Receive acknowledgement
        ssize_t n1 = read(serial_port, &response, 1);

        // Receive encoder count
        ssize_t n2 = read(serial_port, &changes, 1);

        if (n1 == 1 && n2 == 1 && response == 'K')
        {
            // Calculate RPM (assuming approximately 1 second)
            uint16_t rpm_x10 = ((uint16_t)changes * 600U) / 96U;

            printf("Encoder changes: %u\n",
                   (unsigned int)changes);

            printf("Motor speed: %u.%u RPM\n\n",
                   rpm_x10 / 10,
                   rpm_x10 % 10);
        }
        else
        {
            printf("No valid response from AVR.\n");
        }

        // Send next command after approximately one second
        sleep(1);
    }

    serial_cleanup(serial_port);

    return 0;
}
