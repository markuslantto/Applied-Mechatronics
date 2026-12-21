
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

       uint8_t tick0, tick1, tick2, tick3; //temp
uint8_t min0, min1;
uint8_t max0, max1;


ssize_t n1 = read(serial_port, &status, 1);
ssize_t n2 = read(serial_port, &rpm_low, 1);
ssize_t n3 = read(serial_port, &rpm_high, 1);   
 
ssize_t n4= read(serial_port, &tick0,1);
ssize_t n5 = read(serial_port, &tick1, 1);
ssize_t n6 = read(serial_port, &tick2 , 1);
ssize_t n7 = read(serial_port, &tick3, 1);
ssize_t n8 = read(serial_port, &min0, 1);
ssize_t n9 = read(serial_port, &min1, 1);

ssize_t n10 = read(serial_port, &max0, 1);
ssize_t n11 = read(serial_port, &max1, 1);

if (n1 == 1 && n2 == 1 && n3 == 1 &&
    n4 == 1 && n5 == 1 && n6 == 1 && n7 == 1 &&
    n8 == 1 && n9 == 1 && n10 == 1 && n11 == 1)
{
    uint16_t rpm_x10 =
        (uint16_t)rpm_low | ((uint16_t)rpm_high << 8);

    uint32_t total_ticks =
        (uint32_t)tick0 |
        ((uint32_t)tick1 << 8) |
        ((uint32_t)tick2 << 16) |
        ((uint32_t)tick3 << 24);

    uint16_t min_ticks =
        (uint16_t)min0 | ((uint16_t)min1 << 8);

    uint16_t max_ticks =
        (uint16_t)max0 | ((uint16_t)max1 << 8);

    if (status == 'K')
    {
        printf("Speed: %u.%u RPM | Total: %lu | Min: %u | Max: %u\n",
               rpm_x10 / 10,
               rpm_x10 % 10,
               (unsigned long)total_ticks,
               min_ticks,
               max_ticks);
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
