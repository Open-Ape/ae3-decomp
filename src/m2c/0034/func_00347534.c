#include "common.h"

void func_005AFFB4(s32, void *, s32);

extern u8 D_006B38C8[];
extern s32 D_00697238;

typedef struct {
    void *vtable;
    s32 owner;
    u8 pad8[8];
    u128 a;
    u128 b;
    f32 f0;
} Message;

void func_00347534(s32 owner, u128 a, u128 b, u8 kind, f32 f0)
{
    Message m;
    m.vtable = D_006B38C8;
    m.owner = owner;
    m.a = a;
    m.b = b;
    m.f0 = f0;
    func_005AFFB4(D_00697238, &m, kind);
}
