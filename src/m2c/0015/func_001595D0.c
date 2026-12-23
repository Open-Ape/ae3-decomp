#include "common.h"

typedef struct {
    s32 a;
    s32 pad04[7];
    s32 b;
    s32 pad24[3];
} Info001019B8;

extern s64 D_00731240;
extern s32 D_00649DC4;

s32 func_001019B8(Info001019B8 *);
s32 func_0036EE88(void);
s32 func_0036EEBC(void);
void func_0049A570(char *, s64, s64);
s64 GetTimerSystemTime(void);
s32 func_0015BDE0(void);
void *func_0015BA58(s32, s32);
void func_0015BE88(s32, s32, s32);
s32 func_00284178(void);
s32 func_0035E3C8(void);
s32 func_0015BE30(s32, const char *, char *, char *, s32, s32, s32);

void func_001595D0(void) {
    Info001019B8 info;
    char buf1[0x80];
    char buf2[0x80];
    s32 mode;
    s32 pct;
    s64 a;
    s32 n;
    s32 obj;
    u64 now;

    func_001019B8(&info);
    a = func_0036EE88();
    func_0049A570(buf1, a, func_0036EEBC());
    {
        s64 x = info.a;
        s64 y = info.b;
        func_0049A570(buf2, x, y);
    }
    now = GetTimerSystemTime();
    n = (u64)(now - D_00731240) * 4.0649415e-05f;
    D_00731240 = now;
    pct = n < 0x67 ? 100 : n;
    obj = func_0015BA58(func_0015BDE0(), 2);
#ifdef VERSION_SCPS_15096
    func_0015BE88(obj, 0xC, 448 - 0x1C); /* the picture height is a constant here */
#else
    func_0015BE88(obj, 0xC, D_00649DC4 - 0x1C);
#endif
    /* A conditional expression in all versions: with an if, the Japanese version gets other registers. */
    mode = func_00284178() ? '*' : ':';
    func_0015BE30(obj, "REGN:%s HEAP:%s SYNC%c%d%% STREAM:%d", buf1, buf2, mode, pct, func_0035E3C8());
}
