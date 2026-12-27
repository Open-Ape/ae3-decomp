#include "common.h"

/* Whether the year of a date has 366 days. */
int FortuneDate_isLeapYear(const s32 *p)
{
    s32 year = *p;
    if (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0))
        return 1;
    return 0;
}
