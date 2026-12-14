#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void func_005AFFB4(s32, void *, s32);

extern u8 D_006B38D8[];
extern s32 D_00697238;

typedef struct {
    void *vtable;
    s32 owner;
    u8 pad8[8];
    u128 a;
    u128 b;
} Message;

void func_003474EC(s32 owner, u128 a, u128 b, u8 kind)
{
    Message m;
    m.vtable = D_006B38D8;
    m.owner = owner;
    m.a = a;
    m.b = b;
    func_005AFFB4(D_00697238, &m, kind);
}
