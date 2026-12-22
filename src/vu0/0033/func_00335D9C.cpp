/* matching device: -mvu0-use-vf1-vf31 enables the EE vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Vec dot3(Vec a, Vec b)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return d;
}

/* matching device: the squared length and the result share one variable. */
static inline Vec normalize(Vec v)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline s32 isZero(u128 v)
{
    Words equal = __builtin_mips5900_pceqw((Words)v, (Words)(u128)0);
    s32 mask;
    /* matching device: pack the word mask, then test it for all ones in the same register. */
    asm("ppach %0,$0,%1" : "=r"(mask) : "r"(equal));
    asm("nor %0,$0,%0\n\tsltiu %0,%0,1" : "+r"(mask));
    return mask;
}

/* Layouts inferred from the field accesses. */
struct Camera {
    u8 pad0[0x114];
    f32 zoom;
};
struct Sway {
    u8 pad0[0x80];
    u8 part[0xF8 - 0x80];
    f32 angle[3];
    f32 speed[3];
    f32 size;
    u8 pad114[0x180 - 0x114];
    u128 eye, position, last;
};

extern "C" {
void func_00339F08(void *);
extern Camera *D_00697208;
extern f32 D_00635488;
}

/* Swings two angles like damped springs, kicked by how far the object moved since the last frame. */
extern "C" void func_00335D9C(Sway *self)
{
    func_00339F08(self->part);
    Camera *camera = D_00697208;
    camera->zoom += (1.0f - camera->zoom) * 0.08f;
    if (isZero(self->last))
        self->last = self->position = 0;
    u128 position = self->position;
    Vec delta = sub((Vec)position, (Vec)self->last);
    Vec look = sub((Vec)self->eye, (Vec)position);
    f32 kick = (__builtin_sqrtf(getX(dot3(delta, delta))) + self->size * 2.2f) * 0.01f;
    if (getX(dot3(normalize(look), normalize(delta))) > 0.0f)
        kick = -kick;
    f32 dt = D_00635488;
    for (s32 i = 0; i < 2; i++) {
        self->angle[i] += self->speed[i] * dt;
        self->speed[i] -= self->angle[i] * 40.0f;
        self->angle[i] += kick / (i + 1);
        self->speed[i] -= self->speed[i] * 0.55f;
    }
    self->last = position;
}
