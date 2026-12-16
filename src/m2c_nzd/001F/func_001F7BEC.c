#include "common.h"

typedef struct {
    s32 year;
    s32 month;
    s32 day;
} Date_1F7BEC;

extern s32 func_001F7B28(Date_1F7BEC *);
extern void func_001F7A90(Date_1F7BEC *, s32, s32, s32);

void func_001F7BEC(Date_1F7BEC *d, s32 days)
{
    s32 r, y;

    d->month = 1;
    d->day = 1;
    y = days / 365 + 1;
    while (1) {
        d->year = y;
        y = 12;
        if (days - func_001F7B28(d) >= 0) {
            break;
        }
        y = d->year - 1;
    }
    while (1) {
        d->month = y;
        r = days - func_001F7B28(d) + 1;
        if (r > 0) {
            /* matching device: keep the surrounding instructions in order. */
            __asm__ volatile("" ::: "memory");
            break;
        }
        y = d->month - 1;
    }
    func_001F7A90(d, d->year, d->month, r);
}
