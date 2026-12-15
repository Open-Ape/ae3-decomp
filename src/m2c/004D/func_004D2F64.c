#include "common.h"

typedef struct {
    u8 pad0[0x158];
    f32 f158;
    u8 pad15C[0x24];
} Rec;

typedef struct {
    u8 pad0[0x74];
    Rec *recs;
    s16 *order;
    s32 count;
} Mgr;

void func_004D2F64(Mgr *m)
{
    s32 i;

    for (i = 0; i < m->count; i++) {
        Rec *r = &m->recs[m->order[i]];
        if (r->f158 != 0.0f) {
            r->f158 = 7.0f;
        }
    }
}
