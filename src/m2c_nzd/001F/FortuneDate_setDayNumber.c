#include "common.h"

typedef struct {
    s32 year;
    s32 month;
    s32 day;
} Date_1F7BEC;

extern s32 FortuneDate_getDayNumber(Date_1F7BEC *);
extern void FortuneDate_setDate(Date_1F7BEC *, s32, s32, s32);

/* Sets a date from the number of days since 1 January of the year 1. */
void FortuneDate_setDayNumber(Date_1F7BEC *d, s32 days)
{
    s32 r, y;

    d->month = 1;
    d->day = 1;
    y = days / 365 + 1;
    while (1) {
        d->year = y;
        y = 12;
        if (days - FortuneDate_getDayNumber(d) >= 0) {
            break;
        }
        y = d->year - 1;
    }
    while (1) {
        d->month = y;
        r = days - FortuneDate_getDayNumber(d) + 1;
        if (r > 0) {
            /* matching device: keep the surrounding instructions in order. */
            __asm__ volatile("" ::: "memory");
            break;
        }
        y = d->month - 1;
    }
    FortuneDate_setDate(d, d->year, d->month, r);
}
