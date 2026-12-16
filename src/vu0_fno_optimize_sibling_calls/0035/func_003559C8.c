/* matching device: -fno-optimize-sibling-calls preserves the instruction order and register allocation. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

static inline v4sf Normalize(v4sf v)
{
    /* matching device: take the constant vector from vf0. */
    register v4sf vz asm("vf0");
    v4sf l;
    l = __builtin_mips5900_vmul(15, v, v, l);
    l = __builtin_mips5900_vaddbc(11, l, l, 2, l);
    l = __builtin_mips5900_vaddbc(15, l, l, 4, l);
    return __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, l, 1)), v);
}

static inline v4si SetY(v4si v, f32 y)
{
    v4si low;
    /* matching device: replace the second lane without a memory spill. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4si)__builtin_mips5900_pcpyld(hi, (v2di)low);
}

typedef struct {
    u8 pad[16];
    f32 x, y;
    u8 gap[8];
    f32 left, middle, right;
} State;

f32 func_00359E48(v4sf);
void func_00355794(State *);

typedef f32 (*CB)(f32);
void func_00331EE4(void *, CB, f32, f32);

void func_003559C8(State *self, v4si v, CB callback, f32 scale)
{
    f32 angle = func_00359E48(Normalize((v4sf)SetY(v, 0.0f)));
    func_00331EE4(&self->x, callback, angle, scale);
    func_00355794(self);
}
