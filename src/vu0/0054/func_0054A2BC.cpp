/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix { s128 x, y, z, pos; };
struct Handle { u16 id, generation; };
struct Random;
struct Target;
struct TargetTable {
    u8 pad[12];
    s32 (*lookup)(Target *, s128, Matrix *);
};
struct Target { TargetTable *vt; };

/* Inferred from the three states and their motion updates. */
struct Missile {
    u8 pad0[0x60];
    s128 previous;
    Vec position, direction, spread;
    s128 target, ground;
    u8 padC0[12];
    Handle jet;
    u8 padD0[4];
    f32 timer, life;
    s16 state;
    u16 flags;
    f32 speed, warmup, angle;
    s32 sound;
};

extern "C" {
extern f32 D_00635488;
extern Random D_00698E48;
extern const s128 D_006FB620;
extern const char D_006FB630[], D_006FB648[];
void func_00441F40(Matrix *);
Target *func_00221644();
f32 func_002EA620();
void func_0035AB88(Name *, const char *);
void func_00165578(Handle *, const Name *, s128);
void func_003622A8(s32, s32);
s32 func_0036252C(const Name *, s128, s32, s32, s32, s32, s32, f32);
f32 func_004748AC(Vec, Vec);
f32 func_0036F548(Random *, f32, f32);
void func_0020AF68(Missile *);
}

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec scale(Vec a, f32 f)
{
    return __builtin_mips5900_vmulf(15, a, f, a);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: interleave the new Y with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline s128 setW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

extern "C" void func_0054A2BC(Missile *self)
{
    self->previous = (s128)self->position;
    switch (self->state) {
    case 0: {
        Matrix m;
        func_00441F40(&m);
        Target *target = func_00221644();
        target->vt->lookup(target, D_006FB620, &m);
        s128 base = m.pos;
        self->target = base;
        self->ground = setY(base, func_002EA620());
        self->position = add(self->position, scale(self->direction, self->speed));
        self->speed -= 0.1f;
        if (self->speed > 6.0f)
            self->speed = 6.0f;
        if (self->speed < -6.0f)
            self->speed = -6.0f;
        self->timer -= D_00635488;
        f32 full = 1.0f;
        self->warmup = full <? full - self->timer;
        if (self->timer < 0.0f) {
            Handle handle;
            Name name;
            self->state++;
            func_0035AB88(&name, D_006FB630);
            func_00165578(&handle, &name, (s128)self->position);
            self->jet = handle;
            self->warmup = 1.0f;
            func_003622A8(self->sound, 1);
            func_0035AB88(&name, D_006FB648);
            func_0036252C(&name, (s128)self->position, 64, 64, 0, 0, 0, 1.0f);
        }
        break;
    }
    case 1: {
        f32 x = func_0036F548(&D_00698E48, -1.0f, 1.0f);
        f32 y = func_0036F548(&D_00698E48, 0.1f, 1.0f);
        f32 z = func_0036F548(&D_00698E48, -1.0f, 1.0f);
        self->spread = normalized((Vec)m2c_ee_vec4_bits(x, y, z, 0.0f));
        self->timer = 0.4f;
        self->state++;
    }
    case 2: {
        Vec d = sub(self->position, (Vec)self->target);
        /* The distance to the target becomes the spread around it. */
        f32 radius = __builtin_sqrtf(func_004748AC(d, d));
        if (radius < 50.0f) {
            self->flags |= 2;
            if (radius < 10.0f)
                self->flags |= 1;
            radius = 0.0f;
        } else if (radius > 10000.0f) {
            radius = 1000.0f;
        } else {
            radius = (radius - 50.0f) * (1000.0f / (10000.0f - 50.0f));
        }
        if (!(self->flags & 2)) {
            Vec aim = normalized(sub(add((Vec)self->target, scale(self->spread, radius)), self->position));
            self->speed += func_004748AC(self->direction, aim) * 0.25f;
            if (self->speed < -6.0f)
                self->speed = -6.0f;
            if (self->speed > 6.0f)
                self->speed = 6.0f;
            Vec near = scale(aim, 0.1f);
            Vec turned = normalized(add(scale(self->direction, 0.9f), near));
            self->direction = (Vec)setW((s128)turned, 0.0f);
        }
        self->position = add(self->position, scale(self->direction, self->speed));
        self->timer -= D_00635488;
        if (self->timer < 0.0f)
            self->state = 1;
        break;
    }
    }
    self->angle += 0.31415927f;
    if (self->angle > 3.1415927f)
        self->angle -= 6.2831855f;
    self->life -= D_00635488;
    if (self->life < 0.0f)
        func_0020AF68(self);
}
