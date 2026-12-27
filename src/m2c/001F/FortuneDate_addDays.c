#include "common.h"
#include "m2c_macros.h"

s32 FortuneDate_getDayNumber();
M2C_UNK FortuneDate_setDayNumber(s32, s32);

/* Moves a date by a number of days; the page of the fortune of the day uses it to turn to the next or previous day. */
void FortuneDate_addDays(s32 arg0, s32 arg1) {
    FortuneDate_setDayNumber(arg0, FortuneDate_getDayNumber(arg0) + arg1);
}
