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
s32 func_00257058(Selector *);
s32 func_001F7A34(Date *);
void func_00256EE0(Selector *, s32, s32);
s32 func_00257080(Selector *, s32, s32);
void func_00256F90(Selector *, s32, s32, s8);
}

static inline void fillDays(Calendar *cal, s32 count)
{
    for (s32 i = 0; i < 31; ++i) {
        if (i < count)
            func_00256F90(&cal->days, 0, i, i + 1);
        else
            func_00256F90(&cal->days, 0, i, func_00257080(&cal->days, 0, 31));
    }
}

extern "C" void func_001F5A58(Calendar *cal)
{
    cal->date.year = 2004;
    cal->date.month = func_00257058(&cal->months);
    cal->date.day = func_00257058(&cal->days);
    s32 count = func_001F7A34(&cal->date);
    if (count < cal->date.day) {
        cal->date.day = count;
        func_00256EE0(&cal->days, 0, count - 1);
    }
    cal->count = count;
    fillDays(cal, count);
}
