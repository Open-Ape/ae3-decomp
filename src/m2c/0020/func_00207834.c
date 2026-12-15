#include "common.h"

typedef struct {
    u8 pad0[0x20];
    _Bool active;
    u8 pad21[3];
    s32 owner;
    u8 pad28[0xC];
    s32 handle;
    u8 pad38[0x18];
    u8 x50[0x38];
    s32 x88;
    u8 pad8C[0x180 - 0x8C];
} Ent;

typedef struct {
    u8 pad[0x74];
    Ent *ents;
    s16 *order;
    s32 count;
} Mgr;

extern Mgr *D_006478D0;
extern void func_002801EC(s32, s32);
extern void func_002465D0(void *);

void func_00207834(void)
{
    Mgr *m = D_006478D0;
    s32 i;

    for (i = 0; i < m->count; i++) {
        Ent *e = m->ents + m->order[i];
        if (e->handle != 0)
            func_002801EC(e->owner, e->handle);
        e->handle = 0;
        e->x88 = 0;
        func_002465D0(e->x50);
        e->active = 0;
    }
    m->count = 0;
}
