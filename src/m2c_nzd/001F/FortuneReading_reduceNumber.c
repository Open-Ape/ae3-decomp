#include "common.h"

/* Adds up the digits of a number until one digit, 11 or 22 is left, as numerology does. */
int FortuneReading_reduceNumber(void *self, int n)
{
    for (;;) {
        if (n < 10 || n == 11 || n == 22) break;
        /* matching device: retain the digit divisor */
        register int d1000 asm("t6") = 1000;
        asm("" : "+r"(d1000));
        int rem = n % d1000;
        /* matching device: keep quotient and remainder divisions separate */
        asm("" : "+r"(n));
        n /= d1000;
        n += rem / 100;
        rem %= 100;
        n += rem / 10;
        n += rem % 10;
    }
    return n;
}
