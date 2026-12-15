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

void func_001F792C(Date *d);
void func_001F7A90(Date *d, s32 y, s32 m, s32 day);
s32 func_001F7A34(Date *d);
void func_00256DA4(void *l, s32 a, s32 b, s32 c, s32 e);
void func_001FEE18(S *s, s32 i, Date *d);
void func_001F7964(Date *d);

void func_001FF180(S *s) {
    Date d;
    s32 n;
    s32 i;

    func_001F792C(&d);
    func_001F7A90(&d, 2004, s->month + 1, 1);
    n = func_001F7A34(&d);
    func_00256DA4(s->list, 1, n, 0, 0);
    if (!(s->unk1518 + 7 < n)) {
        s->unk1310 = s->unk1310 + (n - s->unk1518) - 7;
        s->unk1518 = n - 7;
    }
    i = 0;
    do {
        s32 j = i + 1;
        d.day = j;
        func_001FEE18(s, i, &d);
        i = j;
    } while (i < 31);
    func_001F7964(&d);
}
