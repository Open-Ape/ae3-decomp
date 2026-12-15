#include "common.h"

typedef struct {
    u8 pad[0x20];
    void *unk20;
} T_0025F3F4;

typedef struct {
    u8 pad[0x28];
    T_0025F3F4 *t;
    s32 unk2C;
} V_0025F3F4;

typedef struct {
    s32 unk0;
    V_0025F3F4 *v;
} E_0025F3F4;

typedef struct {
    u8 pad[0x14];
    E_0025F3F4 **arr;
} Tbl_0025F3F4;

s32 func_0025F3F4(Tbl_0025F3F4 **p, s32 i, void **out)
{
    V_0025F3F4 *v = (*p)->arr[i]->v;
    T_0025F3F4 *t = v->t;

    if (t != 0) {
        *out = t->unk20;
        return v->unk2C;
    } else {
        *out = 0;
        return 0;
    }
}
