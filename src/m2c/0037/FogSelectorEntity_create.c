#include "common.h"

typedef struct { void *vt; u8 pad[0x54]; u8 flag; s32 i5C, i60, i64, i68, i6C; u8 params[0x40]; u8 end; } Entity;
void FogParam_construct(void *);
extern u8 D_007182D0[], FogSelectorEntity_vtable[];
void *_Znwj(u32);
void Entity_construct_base(Entity *, void *, s32, s32, s32);

Entity *FogSelectorEntity_create(s32 a) {
    /* matching device: preserve the unused 16-byte stack slot. */
    u8 scratch[16];
    Entity *p = _Znwj(0xC0);
    Entity_construct_base(p, D_007182D0, 0xC0, a, 5);
    p->flag = 0;
    p->i5C = 0;
    p->i60 = 0;
    p->vt = FogSelectorEntity_vtable;
    p->i64 = 0;
    p->i68 = 0;
    p->i6C = 0;
    FogParam_construct(p->params);
    p->end = 0;
    return p;
}
