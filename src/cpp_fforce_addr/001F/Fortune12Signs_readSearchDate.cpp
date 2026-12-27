/* matching device: -fforce-addr keeps the date and selector addresses across calls. */
#include "common.h"

/* The year constant and the 31-entry day selector suggest a calendar. */
struct Selector { u8 data[0x18]; };
struct Date { s32 year, month, day; };
struct Calendar {
    u8 pad[0x7D8];
    Date date;
    u8 gap[0x2C];
    Selector months;
    u8 pad828[4];
    Selector days;
    s32 count;
};
extern "C" {
s32 CursorGrid_getChosenCell(Selector *);
s32 FortuneDate_getDaysInMonth(Date *);
void CursorGrid_setPlace(Selector *, s32, s32);
s32 CursorGrid_getCell(Selector *, s32, s32);
void CursorGrid_setCell(Selector *, s32, s32, s8);
}

static inline void fillDays(Calendar *cal, s32 count)
{
    for (s32 i = 0; i < 31; ++i) {
        if (i < count)
            CursorGrid_setCell(&cal->days, 0, i, i + 1);
        else
            CursorGrid_setCell(&cal->days, 0, i, CursorGrid_getCell(&cal->days, 0, 31));
    }
}

/* Takes month and day from the search fields and limits the day to the length of the month (of the year 2004, so
 * February has 29 days). */
extern "C" void Fortune12Signs_readSearchDate(Calendar *cal)
{
    cal->date.year = 2004;
    cal->date.month = CursorGrid_getChosenCell(&cal->months);
    cal->date.day = CursorGrid_getChosenCell(&cal->days);
    s32 count = FortuneDate_getDaysInMonth(&cal->date);
    if (count < cal->date.day) {
        cal->date.day = count;
        CursorGrid_setPlace(&cal->days, 0, count - 1);
    }
    cal->count = count;
    fillDays(cal, count);
}
