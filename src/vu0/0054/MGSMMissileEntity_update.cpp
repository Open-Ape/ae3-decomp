/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
#include "game/entity/MGSMMissileEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

typedef simd::Octaword Name;
struct Matrix { s128 x, y, z, pos; };
struct Random;

extern "C" {
extern f32 D_00635488;
extern Random D_00698E48;
extern const s128 D_006FB620;
extern const char D_006FB630[], D_006FB648[];
void func_00441F40(Matrix *);
Entity *getPlayer();
f32 func_002EA620();
void Octaword_fromText(Name *, const char *);
void func_00165578(MGSMMissileHandle *, const Name *, s128);
void func_003622A8(s32, s32);
s32 func_0036252C(const Name *, s128, s32, s32, s32, s32, s32, f32);
f32 func_004748AC(Vec, Vec);
f32 func_0036F548(Random *, f32, f32);
void Entity_kill(Entity *);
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

extern "C" void MGSMMissileEntity_update(MGSMMissileEntity *self)
{
    *(s128 *)&self->previous = (s128)self->current;
    switch (self->phase) {
    case 0: {
        Matrix m;
        func_00441F40(&m);
        Entity *target = getPlayer();
        target->getMatrix(D_006FB620, &m);
        s128 base = m.pos;
        self->target = (simd::Vector)base;
        self->ground = (simd::Vector)setY(base, func_002EA620());
        self->current = add(self->current, scale(self->direction, self->speed));
        self->speed -= 0.1f;
        if (self->speed > 6.0f)
            self->speed = 6.0f;
        if (self->speed < -6.0f)
            self->speed = -6.0f;
        self->timer -= D_00635488;
        f32 full = 1.0f;
        self->markScale = full <? full - self->timer;
        if (self->timer < 0.0f) {
            MGSMMissileHandle handle;
            Name name;
            self->phase++;
            Octaword_fromText(&name, D_006FB630);
            func_00165578(&handle, &name, (s128)self->current);
            self->jet = handle;
            self->markScale = 1.0f;
            func_003622A8(self->sound, 1);
            Octaword_fromText(&name, D_006FB648);
            func_0036252C(&name, (s128)self->current, 64, 64, 0, 0, 0, 1.0f);
        }
        break;
    }
    case 1: {
        f32 x = func_0036F548(&D_00698E48, -1.0f, 1.0f);
        f32 y = func_0036F548(&D_00698E48, 0.1f, 1.0f);
        f32 z = func_0036F548(&D_00698E48, -1.0f, 1.0f);
        self->spread = normalized((Vec)m2c_ee_vec4_bits(x, y, z, 0.0f));
        self->timer = 0.4f;
        self->phase++;
    }
    case 2: {
        Vec d = sub(self->current, self->target);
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
            Vec aim = normalized(sub(add(self->target, scale(self->spread, radius)), self->current));
            self->speed += func_004748AC(self->direction, aim) * 0.25f;
            if (self->speed < -6.0f)
                self->speed = -6.0f;
            if (self->speed > 6.0f)
                self->speed = 6.0f;
            Vec near = scale(aim, 0.1f);
            Vec turned = normalized(add(scale(self->direction, 0.9f), near));
            self->direction = (Vec)setW((s128)turned, 0.0f);
        }
        self->current = add(self->current, scale(self->direction, self->speed));
        self->timer -= D_00635488;
        if (self->timer < 0.0f)
            self->phase = 1;
        break;
    }
    }
    self->markAngle += 0.31415927f;
    if (self->markAngle > 3.1415927f)
        self->markAngle -= 6.2831855f;
    self->life -= D_00635488;
    if (self->life < 0.0f)
        Entity_kill(self);
}
