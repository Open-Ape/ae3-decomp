#include "common.h"

typedef struct Date {
    s32 year;
    s32 month;
    s32 day;
} Date;

extern s32 D_00646A38[];
s32 FortuneDate_isLeapYear(Date *d);

/* Number of days from 1 January of the year 1 to a date; used for differences and to vary the fortunes by day. */
s32 FortuneDate_getDayNumber(Date *d) {
    s32 y = d->year;
    s32 m = d->month - 1;
    s32 day = d->day;
    s32 y1 = y - 1;
    s32 n = day - 1;
    if (FortuneDate_isLeapYear(d)) {
        if (d->month > 2) n++;
    }
    return y1 * 365 + y1 / 4 - y1 / 100 + n + (D_00646A38[m] + y1 / 400);
}
