#include <stdio.h>
#include <pico/stdio.h>

#include "max1704x.h"

int main()
{
    stdio_init_all();

    i2c_init(i2c0, 100000);

    max1704x_t gauge;
    max1704x_init(&gauge, 4, 5, 0x36, i2c0);

    max1704x_quick_start(&gauge);

    float v, p;

    while (1)
    {
        v = max1704x_get_cell_voltage(&gauge);
        p = max1704x_get_cell_percentage(&gauge);
        printf("Voltage: %0.00f\t Percentage: %0.00f\n", v, p);
        
    }

    return 0;
}