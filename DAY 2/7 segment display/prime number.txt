#include "halo.h"

int fw_main(void)
{
    int num, i, flag;
    int digit0, digit1;

    /* Enable 7-segment display */
    WRITE_REGISTER(0x40000000, 0xFF);
    WRITE_REGISTER(0x40000008, 0x00);

    while (1)
    {
        for (num = 2; num <= 99; num++)
        {
            flag = 0;

            /* Check whether num is prime */
            for (i = 2; i < num; i++)
            {
                if (num % i == 0)
                {
                    flag = 1;
                    break;
                }
            }

            /* Display only prime numbers */
            if (flag == 0)
            {
                digit0 = num / 10;
                digit1 = num % 10;

                WRITE_REGISTER(0x40000008,
                               (digit1 << 4) | digit0);

                delay_us(500);
            }
        }
    }

    return 0;
}