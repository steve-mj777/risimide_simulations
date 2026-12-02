#include <stdio.h>
#include "halo.h"

int fw_main(void)
{
    int num =100;
    int digit0, digit1;

    /* Enable 7-segment display */
    WRITE_REGISTER(0x40000000, 0xFF);
    WRITE_REGISTER(0x40000008, 0x00);

    while (1)
    {
        digit0 = num / 10;
        digit1 = num % 10;

        /* Display the number */
        WRITE_REGISTER(0x40000008,
                       (digit1 << 4) | digit0);

        delay_us(250);

        /* Increment even number */
        num -= 1;

        /* Reset after 98 */
        if (num >=100)
        {
            num = 0;
        }
    }

    return 0;
}