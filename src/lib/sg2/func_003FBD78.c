#include "common.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
} Sg2Req;

s32 DIntr(void);
s32 func_0043FBF0(void);
s32 D_0072C62C;
extern Sg2Req D_0074B280[];

s32 func_003FBD78(s32 a, s32 b, s32 c, s32 d) {
    s32 old = DIntr();
    s32 idx = D_0072C62C;
    Sg2Req *r = &D_0074B280[idx];
    r->d = d;
    r->a = a;
    r->b = b;
    r->c = c;
    r->e = -1;
    D_0072C62C = (idx + 1) % 32;
    if (old) {
        func_0043FBF0();
    }
    return idx;
}
