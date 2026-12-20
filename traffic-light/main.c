#include <htc.h>
/*
 * Traffic light controller - 8051AH, 12 MHz (1 us machine cycle)
 * East-West (main road)  : Green 27 s -> Yellow 3 s -> Red 20 s
 * North-South (side road): Red 30 s   -> Green 17 s -> Yellow 3 s
 * One 50 s cycle:
 *   sec  0..26 : EW green,  NS red
 *   sec 27..29 : EW yellow, NS red flashing at 1 Hz (0.5 s on / 0.5 s off)
 *   sec 30..46 : EW red,    NS green
 *   sec 47..49 : NS yellow, EW red flashing at 1 Hz
 * P1 : EW remaining-time display, BCD  low nibble = tens, high nibble = ones
 * P2 : NS remaining-time display, BCD  low nibble = tens, high nibble = ones
 *      (each DCD_HEX on this board has its 4 inputs wired in reverse bit
 *       order, so every BCD nibble is bit-reversed before it is output)
 * P3.0 EW_G   P3.1 EW_Y   P3.2 EW_R   P3.3 NS_G   P3.4 NS_Y   P3.5 NS_R
 */
#define EW_G  0x01
#define EW_Y  0x02
#define EW_R  0x04
#define NS_G  0x08
#define NS_Y  0x10
#define NS_R  0x20
static unsigned char sec;       /* position inside the 50 s cycle, 0..49 */
static unsigned char tick50;    /* 50 ms ticks inside one second, 0..19 */
static unsigned char rev4(unsigned char v)
{
    return (unsigned char)(((v & 0x01) << 3) | ((v & 0x02) << 1) |
                           ((v & 0x04) >> 1) | ((v & 0x08) >> 3));
}
static unsigned char bcd(unsigned char v)
{
    unsigned char t, o;
    t = v / 10;
    o = v % 10;
    return (unsigned char)(rev4(t) | (rev4(o) << 4));
}
static void timer0_init(void)
{
    TMOD = (TMOD & 0xF0) | 0x01;   /* Timer 0, mode 1, 16 bit */
    TH0 = 0x3C;                    /* 65536 - 50000 = 0x3CB0 -> 50 ms */
    TL0 = 0xB0;
    TF0 = 0;
    TR0 = 1;
}
static void update_outputs(void)
{
    unsigned char ew_num, ns_num, leds;
    if (sec < 27) {                /* EW green, NS red */
        ew_num = 27 - sec;
        ns_num = 30 - sec;
        leds = EW_G | NS_R;
    } else if (sec < 30) {         /* EW yellow, NS red blinks, 0.5 s off */
        ew_num = 30 - sec;
        ns_num = 30 - sec;
        leds = EW_Y | ((tick50 < 10) ? NS_R : 0);
    } else if (sec < 47) {         /* EW red, NS green */
        ew_num = 50 - sec;
        ns_num = 47 - sec;
        leds = EW_R | NS_G;
    } else {                       /* NS yellow, EW red blinks, 0.5 s off */
        ew_num = 50 - sec;
        ns_num = 50 - sec;
        leds = NS_Y | ((tick50 < 10) ? EW_R : 0);
    }
    P1 = bcd(ew_num);
    P2 = bcd(ns_num);
    P3 = 0xC0 | leds;
}
void main(void)
{
    sec = 0;
    tick50 = 0;
    timer0_init();
    for (;;) {
        if (TF0) {
            TF0 = 0;
            TH0 = 0x3C;
            TL0 = 0xB0;
            if (++tick50 >= 20) {   /* 20 x 50 ms = 1 s */
                tick50 = 0;
                if (++sec >= 50) {
                    sec = 0;
                }
            }
        }
        update_outputs();
    }
}
