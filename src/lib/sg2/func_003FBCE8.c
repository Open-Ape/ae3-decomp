#include "common.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} Sg2Req;

s32 DIntr(void);
s32 func_0043FBF0(void);

s32 D_0072C624;
extern Sg2Req D_00747080[];

s32 func_003FBCE8(s32 a, s32 b, s32 c, s32 d) {
    s32 intr = DIntr();
    s32 n = D_0072C624;
    if (n < 0x400) {
        Sg2Req *e = &D_00747080[n];
        e->a = a;
        e->b = b;
        e->c = c;
        e->d = d;
        D_0072C624 = n + 1;
    }
    if (intr) {
        func_0043FBF0();
    }
    return 0;
}
