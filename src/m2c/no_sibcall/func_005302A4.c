#include "common.h"

typedef struct {
    s32 f0;
    void *f4;
    s32 f8;
    s32 fC;
    s32 kind;
    u8 b14;
} Self;

void func_002B5774(s32, const char *, const char *);
void func_002B5AFC(s32, s32);
u128 func_002B508C(s32, const char *, s32);
f32 func_0044C3A8(u128);
void func_0038C44C(s32, f32, f32, f32);
void *_Znwj(u32);
void func_002A7A24(void *, s32, s32, s32, s32, s32);
void func_002A7B84(void *, f32, f32);
extern char D_006F1CF0[], D_006F1F00[], D_006F1F18[], D_006F1F30[], D_006F1F40[], D_006F1F58[], D_006F1F70[],
    D_006F1F88[], D_006F1F98[], D_006F1F10[];

static inline f32 GetX(u128 v)
{
    f32 f;
    /* matching device: x lane as a single instruction */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

void func_005302A4(Self *self, s32 a1, s32 a2, s32 kind)
{
    f32 zero;
    void *o;
    self->f0 = a1;
    self->f8 = a2;
    self->kind = kind;
    switch (kind) {
    case 0:
        func_002B5774(self->fC, D_006F1CF0, D_006F1F00);
        break;
    case 1:
        func_002B5774(self->fC, D_006F1CF0, D_006F1F18);
        break;
    case 2:
        func_002B5774(self->fC, D_006F1CF0, D_006F1F30);
        break;
    case 3:
        func_002B5774(self->fC, D_006F1CF0, D_006F1F40);
        break;
    case 4:
        func_002B5774(self->fC, D_006F1CF0, D_006F1F58);
        break;
    case 5:
        func_002B5774(self->fC, D_006F1CF0, D_006F1F70);
        break;
#ifndef VERSION_SCPS_15096
    case 6:
        func_002B5774(self->fC, D_006F1CF0, D_006F1F88);
        break;
    case 7:
        func_002B5774(self->fC, D_006F1CF0, D_006F1F98);
        break;
#endif
    }
    zero = 0.0f;
    func_002B5AFC(self->fC, 0);
    self->kind = kind;
    self->b14 = 0;
    {
        u128 v = func_002B508C(self->f8, D_006F1F10, 4);
        f32 y = func_0044C3A8(v);
        func_0038C44C(self->f0, GetX(v), y, zero);
    }
    o = _Znwj(4);
    func_002A7A24(o, 0, 0, 5, 0, 0);
    self->f4 = o;
    func_002A7B84(o, zero, 0.03f);
}
