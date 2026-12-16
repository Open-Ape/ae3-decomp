/* matching device: -fno-optimize-sibling-calls preserves the instruction order. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

typedef struct {
    u8 pad[0x5C];
    f32 height;
    u8 gap[0x800];
    v4si pos;
} Obj;

/* matching device: extract the low word after rotating Y into place. */
static inline f32 GetY(v4si v)
{
    f32 out;
    v = __builtin_mips5900_prot3w(v);
    __asm__("sll %0,%1,0" : "=r"(out) : "r"(v));
    return out;
}

/* matching device: clamp the scale with the EE maximum instruction. */
static inline f32 Max(f32 a, f32 b)
{
    f32 out;
    __asm__("max.s %0,%1,%2" : "=f"(out) : "f"(a), "f"(b));
    return out;
}

void func_00325788(Obj *, u128, f32, f32, f32);

void func_003258D4(Obj *self, u128 v, f32 scale, f32 range, f32 start, f32 end)
{
    f32 t = 1.0f - (self->height - GetY(self->pos)) / range;
    func_00325788(self, v, Max(t, 0.0f) * scale, start, end);
}
