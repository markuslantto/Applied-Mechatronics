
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
       uint8_t status = 0;
uint8_t rpm_low = 0;
uint8_t rpm_high = 0;

ssize_t n1 = read(serial_port, &status, 1);
ssize_t n2 = read(serial_port, &rpm_low, 1);
ssize_t n3 = read(serial_port, &rpm_high, 1);

if (n1 == 1 && n2 == 1 && n3 == 1)
{
    uint16_t rpm_x10 =
        (uint16_t)rpm_low |
        ((uint16_t)rpm_high << 8);

    if (status == 'K')
    {
        printf("Motor speed: %u.%u RPM\n",
               (unsigned int)(rpm_x10 / 10),
               (unsigned int)(rpm_x10 % 10));
    }
    else if (status == 'Z')
    {
        printf("Motor speed: 0 RPM\n");
    }
    else if (status == 'W')
    {
        printf("Waiting for encoder measurement...\n");
    }
}
    else
{
        printf("Communication timeout.\n");
}
        // Send next command after approximately one second
        sleep(1);
    }

    serial_cleanup(serial_port);

    return 0;
}
