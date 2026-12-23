#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the reciprocal square roots. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* matching device: values kept over a call go through the word vector type into a general register. */
typedef int Words __attribute__((vector_size(16)));

struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Matrix {
    s128 x, y, z, w;
    Matrix() { func_00441F40(this); }
};
/* matching device: the float view keeps the name copies in order with the float stores around them. */
union Bits { s128 q; f32 f[4]; };
struct Name { Bits lo, hi; };
struct Pad {
    u32 held, pressed;
    bool isHeld(u32 mask) const { return (held & mask) != 0; }
    bool isPressed(u32 mask) const { return (pressed & mask) != 0; }
};
/* The handle is copied as one unaligned word. */
/* The nontrivial copy returns it through a hidden pointer, the first parameter in the definitions of
   func_0016563C and func_00165578. */
struct Handle {
    char id[4];
    Handle(const Handle &h) { *this = h; }
};
struct Point {
    s128 q;
    Point() {}
};
struct Aim { u8 pad0[0x30]; s128 origin, target; };
struct Params {
    u8 pad0[0x20];
    bool raised;
    u8 pad21[0x41F];
} __attribute__((aligned(16)));
struct Motion {
    s128 direction, position;
    u8 pad20[0xE4];
    f32 speed;
};

/* Layout inferred from the timers, the two weapons, the effect handles and the model calls. */
struct VehicleEntity_tank {
    u8 pad0[0x5C];
    bool manual;
    f32 health, maximum;
    u8 pad68[0x2A8];
    u8 params[0x444];
    u8 shake[0x1C];
    u8 fade[0x10];
    s128 fadePosition;
    u8 pad790[0x10];
    u8 blink[0x20];
    Motion motion;
    u8 pad8D0[0x80];
    s128 worldX, worldY, worldZ, worldW;
    u8 pad990[0xA0];
    void *model;
    bool active;
    s32 state;
    u8 padA3C[0x24];
    Aim *aim;
    f32 elapsed, angle, rapid, heavy;
    f32 timers[3];
    s32 joints[3];
    Handle effects[3];
    u8 padA98[0x18];
    Name heavyEffect, rapidEffect;
};

extern "C" {
extern const Pad D_006496F8;
extern const f32 D_00635488;
extern const Name D_0071FB70, D_0071FB90, D_0071FBB0, D_0071FBD0, D_0071FBF0, D_0071FC10;
extern const char D_0071FC30[], D_0071FC48[];
/* matching device: this call passes more arguments than the matched definition takes. */
void func_003A6AF0(VehicleEntity_tank *);
void func_003A6224(void *, f32);
void func_003A640C(void *, f32);
void func_003A6700(void *, f32);
void func_003A60C8(VehicleEntity_tank *);
void func_003A0028(Motion *);
void func_003A02D8(Motion *, void *);
void func_003A0670(Motion *, Vec, s128);
void func_003A06F8(Motion *, Vec, s128);
void func_003A0328(Motion *, f32);
void func_003A05D0(Motion *, f32);
void func_003A1ED4(VehicleEntity_tank *);
void func_003A2558(VehicleEntity_tank *, f32);
void *func_003A5AC4();
void *func_003A5AB8();
void BulletEntity_006AEAB8_create(void *, void *, s128, s128, VehicleEntity_tank *);
void *func_00268AA4(void *);
s32 func_002564AC(void *, const Name &, Matrix *);
s32 func_00256490(void *, s32, Matrix *);
Name Octaword_fromText(const char *);
Handle func_0016563C(const Name &, const Matrix *);
Handle func_00165578(const Name &, s128);
s32 func_001651E4(Handle *);
void *func_001652A8(Handle *);
void func_0015DF6C(void *, const Matrix *);
void func_0016525C(Handle *, s32);
void func_00362178(const Name &);
void func_0028FA34(s32, const Name &, f32, f32);
void func_00619918(f32 *);
f32 func_003A5E1C(VehicleEntity_tank *);
f32 func_003A5F8C(f32);
f32 func_003A6694(void *);
u8 func_003A668C(void *);
void func_003A63F0(void *, s128, s128);
void func_003A58E4(Params *, const void *);
void VehicleEntity_tank_create(Params *);
void Entity_kill(VehicleEntity_tank *);
u8 func_003A6A90(void *);
f32 func_003A69F4(void *);
void func_0026B524(void *, s32);
void func_0026AEEC(void *, s128, f32);
/* matching device: this call passes more arguments than the matched definition takes. */
void func_0026B594(void *);
void func_0026AF80(void *, s32);
void func_0026B3A4(void *, s32);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359E74(Matrix *, s128);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_0044C3C8(Vec, f32);
f32 fastSin(f32);
f32 fastCos(f32);
}

/* matching device: always_inline and const parameters load each constant where it is packed. */
static inline s128 vec4(const f32 x, const f32 y, const f32 z, const f32 w) __attribute__((always_inline));
static inline s128 vec4(const f32 x, const f32 y, const f32 z, const f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline f32 low(Vec v)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

static inline Vec products(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inverse, v);
    return d;
}

/* Replaces the fourth component. */
static inline s128 withW(s128 v, const f32 w)
{
    s128 t = m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v));
    return m2c_ee_pcpyld(t, v);
}

/* Clears the vertical component. */
static inline s128 flat(s128 v)
{
    s128 lo;
    /* matching device: interleave the zero without a scalar move. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(0.0f), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

/* Rotation taking the unit vector a to the unit vector b. */
static inline s128 between(Vec from, Vec b)
{
    Vec a;
    /* matching device: hold the first vector in a vector register from here on. */
    asm("" : "=j"(a) : "0"(from));
    f32 d = low(products(a, b)) + 1.0f;
    f32 len = __builtin_sqrtf(d + d);
    Vec axis = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    return func_0044C3C8(__builtin_mips5900_vmulf(15, axis, 1.0f / len, axis), len * 0.5f);
}

static inline s128 transform(const Vec &x, const Vec &y, const Vec &z, const Vec &w, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, x, v, 1, x);
    a = __builtin_mips5900_vmaddbc(15, a, y, v, 2, y);
    a = __builtin_mips5900_vmaddbc(15, a, z, v, 4, z);
    return (s128)(Words)__builtin_mips5900_vmaddbc(15, a, w, v, 8, v);
}
static inline s128 transform(const Matrix &m, Vec v)
{
    s128 w = m.w;
    Vec a = __builtin_mips5900_vmulbc(15, (Vec &)m.x, v, 1, v);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec &)m.y, v, 2, v);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec &)m.z, v, 4, v);
    return (s128)(Words)__builtin_mips5900_vmaddbc(15, a, (Vec)w, v, 8, v);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    func_00441F70(&m, &a, &b);
    return m;
}

static inline Matrix rotateX(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = vec4(1.0f, 0.0f, 0.0f, 0.0f);
    s128 y = func_0044BD3C(0.0f, c, s, 0.0f);
    s128 z = func_0044BD3C(0.0f, -s, c, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    return Matrix(m);
}

/* Direction from the gun to a point above the aim target, and the frame that faces it. */
static inline s128 aimDirection(VehicleEntity_tank *b, const f32 height)
{
    return (s128)(Words)normalized(sub(add((Vec)vec4(0.0f, height, 0.0f, 0.0f), (Vec)withW(b->aim->target, 1.0f)),
                                       (Vec)withW(b->aim->origin, 1.0f)));
}

static inline Matrix facing(VehicleEntity_tank *b, s128 direction)
{
    s128 rotation = between((Vec)vec4(0.0f, 0.0f, 1.0f, 0.0f), normalized((Vec)flat(direction)));
    Matrix m;
    func_00359E74(&m, rotation);
    m.w = withW(withW(b->aim->origin, 1.0f), 1.0f);
    return m;
}

static inline void fire(VehicleEntity_tank *b, const s128 &position, const s128 &direction)
{
    void *effect = func_003A5AC4();
    BulletEntity_006AEAB8_create(func_003A5AC4(), effect, position, direction, b);
}

static inline void trail(VehicleEntity_tank *b, Matrix &m, void *skeleton, s32 slot, const char *const key)
{
    func_00256490(skeleton, b->joints[slot], &m);
    Handle *effect = &b->effects[slot];
    if (func_001651E4(effect))
        func_0015DF6C(func_001652A8(effect), &m);
    else
        *effect = func_00165578(Octaword_fromText(key), m.w);
}

static inline void stop(Handle *effect)
{
    if (func_001651E4(effect))
        func_0016525C(effect, 1);
}

static inline void shade(VehicleEntity_tank *b, f32 amount)
{
    func_0026B524(b->model, 11);
    func_0026AEEC(b->model, vec4(0.5f, 0.5f, 0.5f, amount), 1.0f - amount);
}

extern "C" void VehicleEntity_tank_update(VehicleEntity_tank *b)
{
    func_003A6AF0(b);
    f32 dt = D_00635488;
    func_003A6224(b->shake, dt);
    func_003A640C(b->fade, dt);
    func_003A6700(b->blink, dt);
    func_003A60C8(b);
    func_003A0028(&b->motion);
    func_003A02D8(&b->motion, &b->worldX);

    if (b->active) {
        const Pad *pad = &D_006496F8;
        if (pad->isHeld(0x1000)) {
            Matrix joint;
            Point dir[2], pos[2];
            b->rapid -= D_00635488;
            if (b->rapid < 0.0f) {
                if (b->manual) {
                    dir[1].q = dir[0].q = aimDirection(b, 3.0f);
                    Matrix m = facing(b, dir[0].q);
                    pos[0].q = transform(m, (Vec)vec4(5.0f, -5.0f, 4.0f, 1.0f));
                    pos[1].q = transform(m, (Vec)vec4(-5.0f, -5.0f, 4.0f, 1.0f));
                } else {
                    {
                        Name name = D_0071FB70;
                        func_002564AC(func_00268AA4(b->model), name, &joint);
                        dir[0].q = joint.z;
                        pos[0].q = joint.w;
                        func_0016563C(b->rapidEffect, &(const Matrix &)(joint * rotateX(1.570796f)));
                    }
                    {
                        Name name = D_0071FB90;
                        func_002564AC(func_00268AA4(b->model), name, &joint);
                        dir[1].q = joint.z;
                        pos[1].q = joint.w;
                        func_0016563C(b->rapidEffect, &(const Matrix &)(joint * rotateX(1.570796f)));
                    }
                }
                b->rapid = 0.2f;
                fire(b, pos[0].q, dir[0].q);
                fire(b, pos[1].q, dir[1].q);
                func_00362178(Name(D_0071FBB0));
            }
        }
        if (b->heavy > 0.0f)
            b->heavy -= D_00635488;
        if (pad->isPressed(0x8000)) {
            Matrix joint;
            if (b->heavy <= 0.0f) {
                s128 pos, dir;
                if (b->manual) {
                    dir = aimDirection(b, 2.0f);
                    Matrix m = facing(b, dir);
                    pos = transform(m, (Vec)vec4(0.0f, -5.0f, 7.0f, 1.0f));
                } else {
                    Name name = D_0071FBD0;
                        func_002564AC(func_00268AA4(b->model), name, &joint);
                    pos = joint.w;
                    dir = joint.z;
                    func_0016563C(b->heavyEffect, &(const Matrix &)(joint * rotateX(1.570796f)));
                    func_003A06F8(&b->motion, scale((Vec &)b->worldY, 100000.0f), pos);
                    func_003A0670(&b->motion,
                                  (Vec)transform((Vec &)b->worldX, (Vec &)b->worldY, (Vec &)b->worldZ, (Vec &)b->worldW,
                                                 (Vec)vec4(0.0f, 1000.0f, -1000.0f, 1.0f)),
                                  b->motion.position);
                }
                b->heavy = 0.5f;
                Name sound = D_0071FBF0;
                func_00362178(sound);
                void *effect = func_003A5AB8();
                BulletEntity_006AEAB8_create(func_003A5AB8(), effect, pos, dir, b);
                sound = D_0071FC10;
                func_0028FA34(0, sound, 1.0f, 1.0f);
            }
        }
    }

    b->elapsed += D_00635488;
    func_00619918(b->timers);
    if (b->active)
        b->motion.speed = func_003A5F8C(func_003A5E1C(b) * 20.0f);
    if (b->health > 0.0f && b->health / b->maximum < 0.8f) {
        Matrix m;
        void *skeleton = func_00268AA4(b->model);
        trail(b, m, skeleton, 0, D_0071FC48);
        if (b->health / b->maximum < 0.6f) {
            trail(b, m, skeleton, 1, D_0071FC48);
            if (b->health / b->maximum < 0.3f)
                trail(b, m, skeleton, 2, D_0071FC30);
        }
    }

    if (!b->active) {
        if (b->health <= 0.0f) {
            if (b->state == 3) {
                b->fadePosition = b->motion.position;
                shade(b, func_003A6694(b->fade));
                if (!func_003A668C(b->fade)) {
                    Params params;
                    func_003A58E4(&params, b->params);
                    params.raised = true;
                    VehicleEntity_tank_create(&params);
                    Entity_kill(b);
                }
            } else {
                func_003A63F0(b->fade, b->motion.position, vec4(1.0f, 1.0f, 1.0f, 0.0f));
                b->state = 3;
                stop(&b->effects[0]);
                stop(&b->effects[1]);
                stop(&b->effects[2]);
            }
        } else if (b->state == 0) {
            if (!func_003A6A90(b->blink)) {
                b->state = 1;
                func_0026B594(b->model);
                func_0026AF80(b->model, 0);
                func_0026B3A4(b->model, 0);
            } else {
                shade(b, func_003A69F4(b->blink));
            }
        }
    }
    func_003A1ED4(b);
    func_003A2558(b, dt);
    func_003A0328(&b->motion, dt);
    func_003A05D0(&b->motion, dt);
}
