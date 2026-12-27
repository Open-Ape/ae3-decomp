#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void playerDebug_add(s32, void *, s32);

extern u8 PlayerDebugLine_vtable[];
extern s32 playerDebug;

typedef struct {
    void *vtable;
    s32 owner;
    u8 pad8[8];
    u128 a;
    u128 b;
} Message;

void playerDebug_addLine(s32 owner, u128 a, u128 b, u8 kind)
{
    Message m;
    m.vtable = PlayerDebugLine_vtable;
    m.owner = owner;
    m.a = a;
    m.b = b;
    playerDebug_add(playerDebug, &m, kind);
}
