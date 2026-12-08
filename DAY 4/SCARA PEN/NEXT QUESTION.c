#include "halo.h"




#define printf sim_printf
extern int sim_printf(const char* fmt, ...);




#define GPIO_DIR  0x40000000
#define GPIO_IN   0x40000004
#define GPIO_OUT  0x40000008








void fw_main(void)
{
    int pulses = 0;




    WRITE_REGISTER(GPIO_DIR, 0x07);
    WRITE_REGISTER(GPIO_OUT, 0x01);
    delay_us(20);




    while (!(READ_REGISTER(GPIO_IN) & 0x08))
    {
        WRITE_REGISTER(GPIO_OUT, 0x05);
        delay_us(20);
        WRITE_REGISTER(GPIO_OUT, 0x01);
        delay_us(200);
        pulses++;
    }




    pulses = 0;
    WRITE_REGISTER(GPIO_OUT, 0x03);
    delay_us(20);




    while (!(READ_REGISTER(GPIO_IN) & 0x10))
    {
        WRITE_REGISTER(GPIO_OUT, 0x07);
        delay_us(20);
        WRITE_REGISTER(GPIO_OUT, 0x03);
        delay_us(200);
        pulses++;
    }




    printf("<t:i> <m:fw> Pulses from HOME to END: %d\n", pulses);




    while (1)
    {
        delay_us(10);
    }
}