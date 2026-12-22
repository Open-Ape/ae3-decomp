#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Actor;
struct Registry;
struct RegistryTable { void *pad[2]; void *(*find)(Registry *, s128); };
struct Registry { RegistryTable *vt; };
struct Self {
    u8 pad[0x150];
    bool moving;
    f32 distance;
    u8 pad158[8];
    Vec start, end, projected;
    s128 target; /* matching device: stored as the raw register, not as a float vector */
    u8 pad1A0[0x20];
    Vec position;
    u8 pad1D0[0x70];
    s32 timer;
};

extern "C" {
extern s128 D_007188E0;
s32 func_0037A8AC(Actor *);
Registry *func_00221644();
s32 func_00381848(void *);
Vec func_0044BE04(Vec);
}

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }
static inline f32 dot(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vmul(15, a, b, a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    /* matching device: reads the low lane from the 128-bit register. */
    f32 result;
    asm("sll %0,%1,0" : "=r"(result) : "r"(v));
    return result;
}
static inline Vec normal(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, v);
    return d;
}

extern "C" void func_005DE0D4(Self *self, Actor *actor, s32, s32, s128 target)
{
    if (func_0037A8AC(actor))
        self->timer = 0;
    Registry *registry = func_00221644();
    if (func_00381848(registry->vt->find(registry, D_007188E0)) == 0 && func_0037A8AC(actor)) {
        self->moving = true;
        Vec dir = normal(sub(self->end, self->start));
        self->target = target;
        Vec p = add(self->start, scale(dir, dot(dir, sub((Vec)target, self->start))));
        self->projected = p;
        Vec d = sub(p, self->start);
        f32 distance = __builtin_sqrtf(dot(d, d));
        self->distance = distance;
        Vec offset = scale(func_0044BE04(sub(self->end, self->start)), distance);
        self->position = add(self->start, offset);
    }
}
