#include "common.h"

typedef struct Date {
    s32 year;
    s32 month;
    s32 day;
    s32 pad[5];
} Date;

typedef struct S {
    u8 pad0[0x12F0];
    s32 month;
    u8 pad12F4[0x1300 - 0x12F4];
    u8 list[0x10];
    s32 unk1310;
    u8 pad1314[0x1518 - 0x1314];
    s32 unk1518;
} S;

void FortuneDate_construct(Date *d);
void FortuneDate_setDate(Date *d, s32 y, s32 m, s32 day);
s32 FortuneDate_getDaysInMonth(Date *d);
void CursorGrid_setSize(void *l, s32 a, s32 b, s32 c, s32 e);
void FortuneToday_setBirthdayRow(S *s, s32 i, Date *d);
void FortuneDate_destruct(Date *d);

/* Fills the rows of the calendar for the chosen month and corrects the first visible day; called at the start and when
 * the month changes. */
void FortuneToday_fillMonth(S *s) {
    Date d;
    s32 n;
    s32 i;

    FortuneDate_construct(&d);
    FortuneDate_setDate(&d, 2004, s->month + 1, 1);
    n = FortuneDate_getDaysInMonth(&d);
    CursorGrid_setSize(s->list, 1, n, 0, 0);
    if (!(s->unk1518 + 7 < n)) {
        s->unk1310 = s->unk1310 + (n - s->unk1518) - 7;
        s->unk1518 = n - 7;
    }
    i = 0;
    do {
        s32 j = i + 1;
        d.day = j;
        FortuneToday_setBirthdayRow(s, i, &d);
        i = j;
    } while (i < 31);
    FortuneDate_destruct(&d);
}
