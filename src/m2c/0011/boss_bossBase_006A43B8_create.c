#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { v4si a; v4si b; } L;
typedef struct { void *vt; u8 pad[0x5C]; v4si q60; v4si q70; } Entity;
extern u8 D_006305E0;
extern char D_006BCBB0[];
extern u8 boss_bossBase_006A43B8_vtable[];
void *_Znwj(u32);
void Entity_construct_base(Entity *, const char *, s32, L *, s32);

s32 boss_bossBase_006A43B8_create(const L *pl) {
    Entity *t;
    L l;
    D_006305E0 = 0;
    t = _Znwj(0x80);
    l = *pl;
    Entity_construct_base(t, D_006BCBB0, 0x80, &l, 6);
    t->q60 = l.a;
    t->vt = boss_bossBase_006A43B8_vtable;
    t->q70 = l.b;
    return 0;
}
