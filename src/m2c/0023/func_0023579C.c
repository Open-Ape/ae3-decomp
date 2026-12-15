#include "common.h"

typedef struct {
    s32 a;
    s32 b;
} Req_0023579C;

typedef struct {
    u8 pad[0x1C];
    s32 x1C[8];
    s32 x3C[8];
} G_0023579C;

extern G_0023579C D_00649910;

void func_0023579C(Req_0023579C *r)
{
    G_0023579C *g = &D_00649910;

    if (r->a != 0) {
        s32 *q = g->x3C;
        q += r->a;
        *q = 2;
    } else if (r->b != 0) {
        s32 *q = g->x1C;
        q += r->b;
        *q = 2;
    }
}
