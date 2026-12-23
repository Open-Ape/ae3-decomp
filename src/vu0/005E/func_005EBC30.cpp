/* matching device: -mvu0-use-vf1-vf31 enables the joint transform and the vector sums. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

/* func_00165578 takes the position as a one-quadword structure. */
struct Vec4 { s128 q; };
struct Name { s128 lo, hi; };
struct Handle { s16 index, serial; };
struct Effect { u8 pad[0x40]; s128 scale; };
struct Matrix { Vec row[4]; };
struct Puff { bool on; Vec pos, velocity; };

/* One wheel of the car (stride 0x210). func_005EA28C sets the initial values. The names are inferred. */
struct Wheel {
    Vec pos, delta;
    s32 joint;
    void *model;
    s32 contact;
    s32 frame;
    u8 pad30[0x30];
    Puff puffs[9];
};

extern "C" {
extern const char D_00719BA0[]; /* fx_com_SmokeRound */
void func_00441F40(Matrix *);
s32 func_00256490(void *, s32, Matrix *);
void Octaword_fromText(Name *, const char *);
void func_00165578(Handle *, const Name *, Vec4);
s32 func_001651E4(Handle *);
Effect *func_001652A8(Handle *);
s128 func_0044BD3C(f32, f32, f32, f32);
}

static inline Vec transform(const Matrix &m, Vec v)
{
    Vec t, o;
    t = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.row[1], v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.row[2], v, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, m.row[3], v, 8, o);
    return o;
}

/* Follows the wheel joint. A smoke puff starts every fourth frame while the contact counter is below three. */
extern "C" void func_005EBC30(Wheel *self)
{
    Matrix m;
    Handle handle;
    Name effect, name;
    ++self->frame;
    ++self->contact;
    Vec old = self->pos;
    func_00441F40(&m);
    func_00256490(self->model, self->joint, &m);
    Vec p = transform(m, unit);
    self->pos = p;
    self->delta = __builtin_mips5900_vsub(15, p, old, old);
    if (self->contact < 3 && !(self->frame & 3)) {
        Octaword_fromText(&name, D_00719BA0);
        effect = name;
        func_00165578(&handle, &effect, *(Vec4 *)&self->pos);
        if (func_001651E4(&handle))
            func_001652A8(&handle)->scale = func_0044BD3C(4.0f, 4.0f, 4.0f, 1.0f);
    }
    for (s32 i = 0; i < 9; i++) {
        /* The byte offset is added to the wheel, so the puff fields keep their offsets from its start. */
        Wheel *slot = (Wheel *)((u8 *)self + i * sizeof(Puff));
        if (slot->puffs[0].on)
            slot->puffs[0].pos = __builtin_mips5900_vadd(15, slot->puffs[0].pos, slot->puffs[0].velocity,
                                                         slot->puffs[0].pos);
    }
}
