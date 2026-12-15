#include "common.h"

extern u8 D_006981F8;
extern char D_00715370[], D_007152F8[], D_00715300[];
void func_00400530(s32, char *);
void *func_0015DA88(void);
void func_0015DAE0(void *, s32);
u64 func_003B11D0(s32, s32, s32, s32, f32);
void func_0015DAD0(void *, s32);
void func_0015DAD8(void *, s32, s32);
void func_0015DAE8(void *, ...);

void func_0036B5F4(void)
{
    if (D_006981F8) {
        char a[512], b[512];
        s32 color;

        func_00400530(0, a);
        func_00400530(1, b);
        func_0015DAE0(func_0015DA88(), -14);
        color = func_003B11D0(255, 255, 255, 128, 1.0f);
        func_0015DAD0(func_0015DA88(), color);
        func_0015DAD8(func_0015DA88(), 30, 100);
        func_0015DAE8(func_0015DA88(), D_00715370);
        func_0015DAE8(func_0015DA88(), D_007152F8, a);
        func_0015DAE8(func_0015DA88(), D_00715300, b);
    }
}
