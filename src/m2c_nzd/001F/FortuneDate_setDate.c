#include "common.h"

typedef struct { s32 y; s32 m; s32 d; u8 pad[0xC]; s32 w; } D;

/* Sets year, month and day and calculates the weekday (0 is Sunday). */
void FortuneDate_setDate(D *p, s32 y, s32 m, s32 d) {
    s32 mm = m;
    p->y = y;
    /* matching device: constrain the lifetime of m. */
    __asm__("" : "+r"(m) : : "memory");
    p->m = m;
    /* matching device: constrain the lifetime of y. */
    __asm__("" : "+r"(y) : : "memory");
    p->d = d;
    if (m < 3) {
        y--;
        /* matching device: constrain the lifetime of y. */
        __asm__("" : "+r"(y));
        mm = m + 12;
    }
    p->w = (y + y / 4 - y / 100 + d + ((26 * mm + 16) / 10 + y / 400)) % 7;
}
