#include "common.h"

void func_005AFFB4(s32, void *, s32);

extern u8 D_006B38A8[];
extern s32 D_00697238;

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

void func_003475C0(s32 owner, u128 a, u128 b, u8 kind, f32 f0, f32 f1, f32 f2)
{
    Message m;
    m.vtable = D_006B38A8;
    m.owner = owner;
    m.a = a;
    m.b = b;
    m.f0 = f0;
    m.f1 = f1;
    m.f2 = f2;
    func_005AFFB4(D_00697238, &m, kind);
}
