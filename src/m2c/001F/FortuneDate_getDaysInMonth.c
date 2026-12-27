#include "common.h"

typedef struct { u8 pad[4]; s32 h4; } S;
extern s32 D_00646A08[];
s32 FortuneDate_isLeapYear(S *);

/* Number of days in the month of a date. */
s32 FortuneDate_getDaysInMonth(S *p) {
    s32 r = D_00646A08[p->h4 - 1];
    if (FortuneDate_isLeapYear(p) != 0 && p->h4 == 2) {
        r++;
    }
    return r;
}
