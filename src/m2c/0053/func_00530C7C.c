#include "common.h"

typedef struct { s128 a, b; } Key;

typedef struct {
    u8 pad0[0x20];
    s32 f20;
    s32 f24;
    f32 f28;
    u8 pad2C[0x2C];
    u64 f58;
} Obj;

typedef struct {
    u8 pad0[8];
    s32 p8;
    Obj *pC;
    u8 pad10[0x60];
    s32 sel;
} Self;

s32 func_0038AA78(void *, s32);
void func_00362178(Key *);
void func_00530544(Self *);
void func_002B4778(Obj *, const char *);
void func_002B46E4(Obj *, const char *);
void func_002B472C(Obj *, const char *);
u128 func_002B508C(Obj *, const char *, s32);
f32 func_0044C3A8(u128);
void func_0038C44C(s32, f32, f32, f32);
extern char D_00699D38[];
extern char D_006F1DB8[], D_006F21A0[], D_006F1DB0[], D_006F21B0[], D_006F21B8[], D_006F21C0[];
extern Key D_006F2180;
extern const char *D_006B0160[];

static inline f32 GetX(u128 v)
{
    f32 f;
    /* matching device: x lane as a single instruction */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

void func_00530C7C(Self *self)
{
    char *pad;
    s32 old;
    self->pC->f58 |= 0xC;
    func_002B4778(self->pC, D_006F1DB8);
    func_002B4778(self->pC, D_006F21A0);
    func_002B46E4(self->pC, D_006F1DB0);
    func_002B46E4(self->pC, D_006F21B0);
    func_002B46E4(self->pC, D_006F21B8);
    func_002B46E4(self->pC, D_006F21C0);
    pad = D_00699D38;
    old = self->sel;
    if (func_0038AA78(pad, 0) == 3) {
        if (--self->sel < 0)
            self->sel = 0;
    } else if (func_0038AA78(pad, 0) == 4) {
        if (++self->sel >= 6)
            self->sel = 5;
    }
    if (old != self->sel) {
        s32 i;
        Key k = D_006F2180;
        func_00362178(&k);
        func_00530544(self);
        self->pC->f20 = 1;
        self->pC->f28 = -1.0f;
        for (i = 0; i < 6; i++)
        {
            const char *n = D_006B0160[i];
            func_002B472C(self->pC, n);
        }
    }
    {
        u128 v = func_002B508C(self->pC, D_006B0160[self->sel], 4);
        f32 y = func_0044C3A8(v);
        func_0038C44C(self->p8, GetX(v), y, 0.2f);
    }
}
