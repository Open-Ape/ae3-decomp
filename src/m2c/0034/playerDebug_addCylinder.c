#include "common.h"

void playerDebug_add(s32, void *, s32);

extern u8 PlayerDebugCylinder_vtable[];
extern s32 playerDebug;

typedef struct {
    void *vtable;
    s32 owner;
    u8 pad8[8];
    u128 a;
    u128 b;
    f32 f0;
    f32 f1;
    f32 f2;
} Message;

void playerDebug_addCylinder(s32 owner, u128 a, u128 b, u8 kind, f32 f0, f32 f1, f32 f2)
{
    Message m;
    m.vtable = PlayerDebugCylinder_vtable;
    m.owner = owner;
    m.a = a;
    m.b = b;
    m.f0 = f0;
    m.f1 = f1;
    m.f2 = f2;
    playerDebug_add(playerDebug, &m, kind);
}
