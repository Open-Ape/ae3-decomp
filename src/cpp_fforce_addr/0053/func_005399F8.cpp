/* matching device: -fforce-addr keeps the per-icon fields relative to one pointer. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Matrix {
    u128 r[4];
};

/* The layouts and field names are inferred from field accesses. */
struct Model {
    u8 pad00[0x30];
    u8 visible;

    void show(s32 on) { visible = on; }
};

/* One icon per gadget on the selection wheel; the RC car has a separate propeller model. */
struct GadgetWheel {
    s32 state[7];
    u8 pad1C[0x14];
    Model *icon[7];
    Model *propeller;
    Matrix origin;
    f32 angle[7];
    f32 target[7];
    bool turned;
    bool clockwise;
    s32 selected;
    s32 fD0;
    f32 phase[7];
    f32 fade[7];
};

extern "C" {
void func_002687E0(Model *, f32, f32, f32);
void func_00268890(Model *, f32, f32, f32);
void func_00268940(Model *, f32, f32, f32);
void func_0026AEEC(Model *, u128, f32);
void func_0026AF80(Model *, s32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void func_005399F8(GadgetWheel *self, f32 scale);
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the low float words in pairs. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

void func_005399F8(GadgetWheel *self, f32 scale)
{
    s32 i;

    if (scale <= 0.0f) {
        for (i = 0; i < 7; i++)
            self->icon[i]->show(0);
        self->propeller->show(0);
        return;
    }
    for (i = 0; i < 7; i++)
        self->icon[i]->show(1);
    self->propeller->show(1);
    if (self->state[5] == 1)
        self->propeller->show(0);

    for (i = 0; i < 7; i++) {
        f32 angle = self->angle[i] + (3.14f - scale * 3.14f);
        f32 x = -func_0036DA14(angle) * scale * 28.0f;
        f32 turn = angle + 6.28f;
        /* matching device: name the offset here so that the later constant loads keep the retail order. */
        f32 rise = 2.0f;
        if (turn >= 3.14f)
            turn -= 6.28f;
        f32 y = func_0036DA14(turn) * scale * 12.0f;
        f32 lift = func_0036DBF4(turn) * scale * 10.0f;
        turn = angle + 3.14f + 0.785f;
        if (turn >= 3.14f)
            turn -= 6.28f;
        f32 depth = func_0036DBF4(turn) * scale * 280.0f;
        f32 bob;
        if (i == self->selected) {
            bob = func_0036DA14(self->phase[i]) * scale * 0.8f;
            f32 phase = self->phase[i];
            if (phase >= 3.14f)
                self->phase[i] = phase - 3.14f;
            else
                self->phase[i] = phase + 0.12f;
        } else {
            bob = func_0036DA14(self->phase[i]) * scale * 0.4f;
            f32 phase = self->phase[i];
            if (phase >= 3.14f)
                self->phase[i] = phase - 3.14f;
            else
                self->phase[i] = phase + 0.04f;
        }
        f32 left = x + lift;
        y += lift;
        f32 back = 600.0f - depth;
        func_002687E0(self->icon[i], left + 32.0f, y + bob - rise, back);
        func_00268940(self->icon[i], scale, scale, scale);
        func_00268890(self->icon[i], 0.0f, 3.14f, 0.0f);
        if (i == 5) {
            func_002687E0(self->propeller, left + 40.0f, y - 3.0f + bob, back);
            func_00268890(self->propeller, 0.0f, 3.14f, 0.0f);
            func_00268940(self->propeller, scale, scale, scale);
        }
        if (self->state[i] == 1)
            func_00268940(self->icon[i], scale * 4.0f, scale * 4.0f, scale * 4.0f);
        if (i == self->selected) {
            self->fade[i] -= 0.08f;
            if (self->fade[i] <= 0.0f)
                self->fade[i] = 0.0f;
        } else {
            self->fade[i] += 0.08f;
            if (self->fade[i] >= 0.6f)
                self->fade[i] = 0.6f;
        }
        func_0026AEEC(self->icon[i], Pack(0.0f, 0.0f, 0.0f, 0.5f), self->fade[i]);
        func_0026AF80(self->icon[i], 1);
    }

    for (i = 0; i < 7; i++) {
        f32 from = self->angle[i];
        f32 to = self->target[i];
        f32 delta;
        while (from < 0.0f) {
            from += 3.14f;
            to += 3.14f;
        }
        while (to < 0.0f) {
            to += 3.14f;
            from += 3.14f;
        }
        /* Unwrap the target in the turning direction, then move three tenths of the way. */
        if (self->clockwise) {
            while (to < from)
                to += 3.14f;
            while ((delta = to - from) > 3.14f)
                to -= 3.14f;
            from = self->angle[i] + delta * 0.3f;
            self->angle[i] = from;
        } else {
            while (from < to)
                to -= 3.14f;
            while ((delta = from - to) > 3.14f)
                to += 3.14f;
            from = self->angle[i] - delta * 0.3f;
            self->angle[i] = from;
        }
    }
    if (self->turned) {
        self->turned = false;
        self->fD0 = 4;
    }
}
