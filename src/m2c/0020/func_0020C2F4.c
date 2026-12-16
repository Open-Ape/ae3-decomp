#include "common.h"

typedef struct { u128 a, b; } Name_0020C2F4;
typedef struct {
    Name_0020C2F4 name;
    u128 z20;
    u128 z30;
    u8 b40;
    s32 m44;
    s32 m48;
    u128 z50;
    u128 z60;
} Desc_0020C2F4;

extern void *_Znwj(u32);
extern void func_004DDF20(void *, Desc_0020C2F4 *);

void *func_0020C2F4(Name_0020C2F4 *name, s32 arg)
{
    void *p = _Znwj(0x80);
    Desc_0020C2F4 d;
    d.name = *name;
    s32 on = 1;
    d.b40 = on;
    d.m44 = on;
    d.z30 = d.z20 = d.z60 = d.z50 = 0;
    d.m48 = arg;
    func_004DDF20(p, &d);
    return p;
}
