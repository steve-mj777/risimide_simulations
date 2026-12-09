#include "halo.h"
#include <stdio.h>
#include <math.h>

#define PI 3.141592653589793
#define RAD_TO_DEG(rad) ((rad) * 180.0 / PI)

#define L1 10.0
#define L2 10.0

/* Convert servo angle to PWM duty cycle */
unsigned int angle_to_duty_us(unsigned int angle)
{
    if (angle > 180) angle = 180;
    return 40000 + (angle * 40000) / 180;
}

/* Inverse kinematics */
void inverse_kinematics(float x, float y, float* t1, float* t2)
{
    float d = (x*x + y*y - L1*L1 - L2*L2) / (2*L1*L2);

    if (d >  1.0) d =  1.0;
    if (d < -1.0) d = -1.0;

    float theta2 = acos(d);
    float theta1 = atan2(y, x) -
                   atan2(L2 * sin(theta2), L1 + L2 * cos(theta2));

    *t1 = RAD_TO_DEG(theta1);
    *t2 = RAD_TO_DEG(theta2);
}

/* Move end-effector */
void move_to(float x, float y)
{
    float t1, t2;
    inverse_kinematics(x, y, &t1, &t2);

    if (t1 < 0)   t1 = 0;
    if (t1 > 180) t1 = 180;
    if (t2 < 0)   t2 = 0;
    if (t2 > 180) t2 = 180;

    WRITE_REGISTER(0x40004004, angle_to_duty_us((unsigned int)t1));
    WRITE_REGISTER(0x40004044, angle_to_duty_us((unsigned int)t2));

    delay_us(200);
}

/* PWM init */
void initialize_pwm(void)
{
    WRITE_REGISTER(0x40004000, 800000);
    WRITE_REGISTER(0x40004040, 800000);
    WRITE_REGISTER(0x40004008, 0x01);
    WRITE_REGISTER(0x40004048, 0x01);
}

/* Linear interpolation */
void move_line(float xs, float ys, float xe, float ye, int steps)
{
    for (int i = 0; i <= steps; i++)
    {
        float x = xs + i * (xe - xs) / steps;
        float y = ys + i * (ye - ys) / steps;
        move_to(x, y);
    }
}

/* Draw regular octagon */
void draw_octagon(void)
{
    int sides = 8;
    int steps = 15;
    float cx = -5.0;    // Center X (within arm reach)
    float cy = 10.0;    // Center Y (within arm reach)
    float radius = 5.0; // Distance from center to each vertex

    float vx[8], vy[8];

    // Compute 8 vertices at 45-degree (PI/4) intervals
    for (int i = 0; i < sides; i++)
    {
        float angle = i * (2.0 * PI / sides);
        vx[i] = cx + radius * cos(angle);
        vy[i] = cy + radius * sin(angle);
    }

    // Draw lines connecting consecutive vertices
    for (int i = 0; i < sides; i++)
    {
        int next = (i + 1) % sides;
        move_line(vx[i], vy[i], vx[next], vy[next], steps);
    }
}

/* Main */
void fw_main(void)
{
    initialize_pwm();

    while (1)
    {
        draw_octagon();
    }
}
