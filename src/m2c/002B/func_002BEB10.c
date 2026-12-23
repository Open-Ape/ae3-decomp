#include "common.h"

typedef struct Obj2BE {
    u8 pad0[0x20];
    u8 sub[0x40];
    s32 count;
    u8 pad64[0xC];
    s32 f70;
} Obj2BE;

s32 func_003AFC08(void *);
s32 func_003B76D0(s32, s32);
u32 func_003B7740(s32, f32);
void func_003B7798(s32, s32);
s32 func_003B7A00(s32, void *);
s32 func_002BE3D0(Obj2BE *self, s32 p);
void func_002BE974(Obj2BE *self, s32 a, void *sub);
extern void *D_00649434;

/* Counts a draw request and, while the count is not negative, emits the packet for it. */
void func_002BEB10(Obj2BE *self)
{
    u8 sp[0x20];
    s32 base;
    s32 p;

    if (++self->count >= 0) {
        base = *(s32 *)((u8 *)D_00649434 + 0x34);
        func_003AFC08(sp);
        func_003B76D0(base, func_003B7A00(base, sp));
        p = func_003B7740(base, 0.0f);
        p = func_002BE3D0(self, p);
        func_003B7798(base, p);
        func_002BE974(self, self->f70, self->sub);
    }
}
