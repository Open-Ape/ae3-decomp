#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 pad8[30];
} Sg2Voice;

s32 D_0072C68C;
extern Sg2Voice D_0074E440[];

s32 Sg2Sequence_allocate(void) {
    s32 base = D_0072C68C;
    s32 ret = -1;
    s32 i;
    s32 next;

    i = 0;
    next = base;
    for (; i < 8; i++) {
        s32 idx = (base + i) & 7;
        Sg2Voice *v = &D_0074E440[idx];
        if (v->unk0 == 0) {
            v->unk0 = 1;
            v->unk4 = base;
            ret = idx;
            next = base + 1;
            break;
        }
    }
    D_0072C68C = next;
    return ret;
}
