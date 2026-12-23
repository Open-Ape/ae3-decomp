#include "game/entity/BarrelEntity.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU normalization and cross product. */
typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0.w supplies one for the reciprocal square root. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix { s128 x, y, z, w; };

extern "C" {
extern const Name D_00715C60;
void Entity_kill(void *);
void func_002464D0(BarrelEntityShake *);
void func_0026B310(void *, s128, f32);
void func_0026B3A4(void *, s32);
void func_002801EC(void *, void *);
void *func_00281870();
void *func_0028197C(void *, const Name &);
f32 Timer_get(f32 *);
void Timer_advance(f32 *, f32);
s128 func_0044C3C8(s128, f32);
s128 func_005BD628(BarrelEntity *, f32);
s32 func_005BE540(BarrelEntity *);
void func_005BE7C8(BarrelEntity *);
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

extern "C" void BarrelEntity_update(BarrelEntity *self)
{
    self->frames++;
    self->previous = self->transform;
    Timer_advance(&self->time, 1.0f);
    Timer_advance(&self->pathTime, self->settings.rate);
    Timer_advance(&self->hitTime, 1.0f);
    self->fallSpeed += self->gravity;
    self->height += self->fallSpeed;
    if (self->height < getY(func_005BD628(self, Timer_get(&self->pathTime))) + self->settings.radius)
        func_005BE7C8(self);
    s128 position = setY(func_005BD628(self, Timer_get(&self->pathTime)), self->height);
    (s128 &)self->transform.position = position;
    Vec delta = sub((Vec)position, (Vec)(s128 &)self->previous.position);
    Vec up = (Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 1.0f);
    Vec direction = normalize((Vec)setY((s128)delta, 0.0f));
    (s128 &)self->rotation = between(up, direction);
    if (func_005BE540(self)) {
        if (self->model) {
            void *registry = func_00281870();
            Name name = D_00715C60;
            func_002801EC(func_0028197C(registry, name), self->model);
            self->model = 0;
        }
        Entity_kill(self);
    } else {
        func_002464D0(&self->shake);
        s128 offset = (s128 &)self->shake.offset;
        if (self->shake.active) {
            func_0026B310(self->model, setW(offset, 1.0f), getW(offset));
        } else {
            func_0026B3A4(self->model, 0);
        }
    }
}
