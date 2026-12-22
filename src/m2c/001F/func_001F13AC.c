#include "common.h"

typedef struct { u16 a; u16 b; } Pair13AC;
extern Pair13AC D_0063F9C0[];

u16 func_001F13AC(s32 arg0) {
    s32 lo;
    s32 hi;
    s32 mid;
    u32 key;
    Pair13AC *p;

    lo = 0;
    key = arg0 & 0xFFFF;
    hi = 0x1ADF;
    do {
        mid = (lo + hi) / 2;
        p = &D_0063F9C0[mid];
        if (key == p->a) {
            return p->b;
        }
        if (key < p->a) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    } while (lo < hi);
    return 0;
}
