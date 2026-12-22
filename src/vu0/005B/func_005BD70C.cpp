#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU normalization and cross product. */
typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0.w supplies one for the reciprocal square root. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix { s128 x, y, z, w; };
struct Entry { s128 pos, dir, scale; Matrix matrix; };
struct Shake { u8 pad[0x10]; s128 offset; s32 active; };

/* Layout shared with the other handlers of this object. Field roles are inferred. */
struct Self {
    u8 pad0[0x58];
    f32 clock;
    f32 counter;
    u8 pad60[0x100 - 0x60];
    f32 rate;
    f32 bounce;
    f32 radius;
    u8 pad10C[0x158 - 0x10C];
    f32 height;
    f32 speed;
    f32 gravity;
    u8 pad164[0x170 - 0x164];
    Entry current;
    u8 pad1E0[4];
    s32 frames;
    bool active;
    void *model;
    Entry previous;
    s128 rotation;
    f32 age;
    u8 pad274[0x290 - 0x274];
    Shake shake;
};

extern "C" {
extern const Name D_00715C60;
void func_0020AF68(void *);
void func_002464D0(Shake *);
void func_0026B310(void *, s128, f32);
void func_0026B3A4(void *, s32);
void func_002801EC(void *, void *);
void *func_00281870();
void *func_0028197C(void *, const Name &);
f32 func_0037A6E4(f32 *);
void func_0037A738(f32 *, f32);
s128 func_0044C3C8(s128, f32);
s128 func_005BD628(Self *, f32);
s32 func_005BE540(Self *);
void func_005BE7C8(Self *);
}

template <class T> static inline f32 low(T v)
{
    f32 f;
    /* matching device: read the low word of a quadword register as a float. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 getY(s128 v) { return low(m2c_ee_prot3w(v)); }
static inline f32 getW(s128 v) { return low(m2c_ee_prot3w(m2c_ee_pcpyud(v, 0))); }

static inline s128 setY(s128 v, f32 y)
{
    s128 high = m2c_ee_pcpyud(v, v);
    s128 xy;
    /* matching device: insert the height into the second lane. */
    __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(high, xy);
}

static inline s128 setW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec sum(Vec v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

static inline Vec normalize(Vec v)
{
    /* matching device: the sum and the scaled vector share vf3. */
    register Vec d asm("vf3") = sum(__builtin_mips5900_vmul(15, v, v, v));
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, d);
}

static inline f32 dot(Vec a, Vec b)
{
    return low(sum(__builtin_mips5900_vmul(15, a, b, a)));
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* Shortest rotation from one unit vector to another. */
static inline s128 between(Vec a, Vec to)
{
    /* matching device: keep the first vector in vf2 for the dot and cross products. */
    register Vec from asm("vf2") = a;
    __asm__("" : "+j"(from));
    f32 d = dot(from, to) + 1.0f;
    Vec axis = cross(from, to);
    /* matching device: the second vector stays live, so the axis replaces the first. */
    __asm__("" : "+j"(axis) : "j"(to));
    f32 length = __builtin_sqrtf(d + d);
    axis = __builtin_mips5900_vmulf(15, axis, 1.0f / length, axis);
    return func_0044C3C8((s128)axis, length * 0.5f);
}

extern "C" void func_005BD70C(Self *self)
{
    self->frames++;
    self->previous = self->current;
    func_0037A738(&self->age, 1.0f);
    func_0037A738(&self->counter, self->rate);
    func_0037A738(&self->clock, 1.0f);
    self->speed += self->gravity;
    self->height += self->speed;
    if (self->height < getY(func_005BD628(self, func_0037A6E4(&self->counter))) + self->radius)
        func_005BE7C8(self);
    s128 position = setY(func_005BD628(self, func_0037A6E4(&self->counter)), self->height);
    self->current.pos = position;
    Vec delta = sub((Vec)position, (Vec)self->previous.pos);
    Vec up = (Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 1.0f);
    Vec direction = normalize((Vec)setY((s128)delta, 0.0f));
    self->rotation = between(up, direction);
    if (func_005BE540(self)) {
        if (self->model) {
            void *registry = func_00281870();
            Name name = D_00715C60;
            func_002801EC(func_0028197C(registry, name), self->model);
            self->model = 0;
        }
        func_0020AF68(self);
    } else {
        func_002464D0(&self->shake);
        s128 offset = self->shake.offset;
        if (self->shake.active) {
            func_0026B310(self->model, setW(offset, 1.0f), getW(offset));
        } else {
            func_0026B3A4(self->model, 0);
        }
    }
}
