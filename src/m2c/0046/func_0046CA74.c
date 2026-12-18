#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_00108990(s32 *, f32);
void func_0010DB3C(s32, s32);
/* The camera setup call passes the child in a0. The callee ignores it. */
void func_00110494();
void func_00111B14(void *, void *);
s32 func_00112CC4(void);
void func_0046CB80(void *);
extern s32 D_00630C88, D_006A49C0, D_006BEA50, D_006BEA60;

void func_0046CA74(void *self, void *parent)
{
    func_00111B14(self, parent);
    M2C_FIELD(self, s32 **, 0) = &D_006A49C0;
    void *child = _Znwj(0x1450);
    func_0046CB80(child);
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
