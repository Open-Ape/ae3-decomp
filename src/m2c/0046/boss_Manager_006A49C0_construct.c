#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_00108990(s32 *, f32);
void func_0010DB3C(s32, s32);
/* The camera setup call passes the child in a0. The callee ignores it. */
void func_00110494();
void boss_Manager_construct_base(void *, void *);
s32 func_00112CC4(void);
void boss_Red_construct(void *);
extern s32 D_00630C88, boss_Manager_006A49C0_vtable, D_006BEA50, D_006BEA60;

void boss_Manager_006A49C0_construct(void *self, void *parent)
{
    boss_Manager_construct_base(self, parent);
    M2C_FIELD(self, s32 **, 0) = &boss_Manager_006A49C0_vtable;
    void *child = _Znwj(0x1450);
    boss_Red_construct(child);
    M2C_FIELD(self, void **, 0x5C) = child;
    func_0010DB3C((s32)&D_00630C88, 10);
    func_00110494(M2C_FIELD(self, void **, 0x5C));
    s32 mode = func_00112CC4();
    switch (mode) {
    case 0: case 1: goto low;
    case 2: goto high;
    default: return;
    }
low:
    func_00108990(&D_006BEA50, 0.0f);
    return;
high:
    func_00108990(&D_006BEA60, 0.0f);
    return;
}
