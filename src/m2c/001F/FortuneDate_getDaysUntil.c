#include "common.h"

s32 FortuneDate_getDayNumber(s32);

/* Number of days from this date to another one; used for the age in days and the day of the year. */
s32 FortuneDate_getDaysUntil(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = FortuneDate_getDayNumber(arg1);
    return temp_s0 - FortuneDate_getDayNumber(arg0);
}
