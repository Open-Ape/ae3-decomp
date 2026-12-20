/* matching device: -Os -G0 -fno-optimize-sibling-calls to keep the final timer call in this frame. */
#include "common.h"
#include "m2c_macros.h"

typedef int Words __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

static inline f32 GetY(Words v)
{
    f32 y;
    Words r = __builtin_mips5900_prot3w(v);
    /* matching device: take the low word of the rotated vector. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(r));
    return y;
}

f32 func_0057F658(f32);
f32 func_0057F63C(f32);
void func_003319A4(void *, Words, s32, f32);
Vec func_00331AA8(void *);
f32 func_00331948(f32 *);

/* The Y extraction and the parabolic callback suggest a timed arc. */
void func_003562D0(void *self, Words start, Words end, f32 duration, f32 height)
{
    M2C_FIELD(self, Words *, 0x10) = start;
    f32 *timer = &M2C_FIELD(self, f32 *, 0x40);
    f32 y = GetY(start);
    f32 to = GetY(end);
    f32 top = y + height;
    M2C_FIELD(self, s32 *, 0x48) = (s32)func_0057F658;

    M2C_FIELD(self, f32 *, 0x4C) = to;
    M2C_FIELD(self, f32 *, 0x50) = to;
    /* matching device: keep the destination Y word live through the peak store
     * so the next constant address forms after it. */
    asm("swc1 %1,%0" : "=m"(M2C_FIELD(self, f32 *, 0x54)) : "f"(top), "r"(to));
    M2C_FIELD(self, f32 *, 0x44) = duration;

    f32 t = (__builtin_sqrtf(16.0f - ((y - to) / (top - to)) * 16.0f) + -4.0f) * -0.125f;
    *timer = t * duration;
    func_003319A4(self, end, (s32)func_0057F63C, duration * (1.0f - t));
    func_00331AA8(self);
    func_00331948(timer);
}
