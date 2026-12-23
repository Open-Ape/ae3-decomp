#include "data_select.h"

typedef struct { s128 a, b; } Key;

typedef struct CardPanel {
    u8 pad00[0x20];
    s32 f20;
    s32 f24;
    f32 speed;
    u8 pad2C[0x2C];
    u64 f58;
} CardPanel;

s32 func_0038AA78(void *, s32);
void func_00362178(Key *);
void func_00530544(DataSelect *);
void func_002B4778(CardPanel *, const char *);
void func_002B46E4(CardPanel *, const char *);
void func_002B472C(CardPanel *, const char *);
u128 func_002B508C(CardPanel *, const char *, s32);
f32 func_0044C3A8(u128);
void func_0038C44C(struct CardCursor *, f32, f32, f32);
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

/* Moves the choice to the last or the next place and takes the cursor along. */
void func_00530C7C(DataSelect *self)
{
    char *pad;
    s32 old;
    self->base->f58 |= 0xC;
    func_002B4778(self->base, D_006F1DB8);
    func_002B4778(self->base, D_006F21A0);
    func_002B46E4(self->base, D_006F1DB0);
    func_002B46E4(self->base, D_006F21B0);
    func_002B46E4(self->base, D_006F21B8);
    func_002B46E4(self->base, D_006F21C0);
    pad = D_00699D38;
    old = self->index;
    if (func_0038AA78(pad, 0) == 3) {
        if (--self->index < 0)
            self->index = 0;
    } else if (func_0038AA78(pad, 0) == 4) {
        if (++self->index >= MC_SLOTS)
            self->index = MC_SLOTS - 1;
    }
    if (old != self->index) {
        s32 i;
        Key k = D_006F2180;
        func_00362178(&k);
        func_00530544(self);
        self->base->f20 = 1;
        self->base->speed = -1.0f;
        for (i = 0; i < MC_SLOTS; i++)
        {
            const char *n = D_006B0160[i];
            func_002B472C(self->base, n);
        }
    }
    {
        u128 v = func_002B508C(self->base, D_006B0160[self->index], 4);
        f32 y = func_0044C3A8(v);
        func_0038C44C(self->cursor, GetX(v), y, 0.2f);
    }
}
