#include "halo.h"


#define printf sim_printf
extern int sim_printf(const char* fmt, ...);


#define GPIO_DIR  0x40000000
#define GPIO_IN   0x40000004
#define GPIO_OUT  0x40000008


#define TOTAL_MM  18.5


void fw_main(void)
{
    int steps = 0;


    WRITE_REGISTER(GPIO_DIR, 0x07);
    WRITE_REGISTER(GPIO_OUT, 0x01);
    delay_us(20);


    while (!(READ_REGISTER(GPIO_IN) & 0x08))
    {
        WRITE_REGISTER(GPIO_OUT, 0x05);
        delay_us(20);
        WRITE_REGISTER(GPIO_OUT, 0x01);
        delay_us(200);
        steps++;
    }


    if (!(READ_REGISTER(GPIO_IN) & 0x08))
    {
        printf("<t:i> <m:fw> ERROR: HOME not reached\n");
        while (1) delay_us(10);
    }


    printf("<t:i> <m:fw> Initial height above ground: %dmm\n", steps);
    printf("<t:i> <m:fw> Remaining upward travel from initial position: %.1fmm\n", TOTAL_MM - steps);
    printf("<t:i> <m:fw> Height after 5 steps down from initial position: %dmm\n", steps - 5);
    printf("<t:i> <m:fw> Steps to raise 10mm from the home: %d steps\n", 10);
    printf("<t:i> <m:fw> Height after five steps down from the end: %.1fmm\n", TOTAL_MM - 5);


    while (1)
    {
        delay_us(10);
    }
}