#include "common.h"

typedef struct { void *vt; u8 pad[0x58]; s32 i5C; s32 i60; u8 pad2[0xC]; } Entity;
extern Entity *D_00693A58;
extern u8 D_006FA680[], MGSItemanEntity_vtable[];
void *_Znwj(u32);
void Entity_construct_base(Entity *, void *, s32, s32, s32);

Entity *MGSItemanEntity_create(s32 a) {
    Entity *p = _Znwj(0x70);
    Entity_construct_base(p, D_006FA680, 0x70, a, 8);
    p->i5C = 0;
    p->i60 = 0;
    p->vt = MGSItemanEntity_vtable;
    if (D_00693A58 == NULL) {
        D_00693A58 = p;
    }
    return p;
}
