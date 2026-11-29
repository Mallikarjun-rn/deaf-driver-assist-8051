#include <reg51.h>

sbit LED_L = P3^0;  sbit LED_R = P3^1;  sbit LED_B = P3^2;
sbit MOTOR = P3^3;  sbit BUZ   = P3^4;

#define DANGER_CM 30
#define WARN_CM   100

/* Change these in the Watch window to simulate sensor distances (cm) */
unsigned int dl = 150, dr = 150, db = 150;

void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for (i = 0; i < ms; i++) for (j = 0; j < 112; j++);
}

void main() {
    unsigned int min;
    bit blink = 0;
    P3 = 0x00;

    while (1) {
        blink = !blink;
        LED_L = LED_R = LED_B = 0;
        MOTOR = 0; BUZ = 0;

        if (dl < DANGER_CM) LED_L = 1; else if (dl < WARN_CM) LED_L = blink;
        if (dr < DANGER_CM) LED_R = 1; else if (dr < WARN_CM) LED_R = blink;
        if (db < DANGER_CM) LED_B = 1; else if (db < WARN_CM) LED_B = blink;

        min = dl; if (dr < min) min = dr; if (db < min) min = db;
        if (min < DANGER_CM)    { MOTOR = 1; BUZ = 1; }
        else if (min < WARN_CM) { MOTOR = blink; }

        delay_ms(300);
    }
}