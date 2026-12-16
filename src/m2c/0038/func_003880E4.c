#include "common.h"
#include "m2c_macros.h"

typedef int v4si __attribute__((vector_size(16)));
void func_00387D40(void *);

/* matching device: pack float pairs without a numeric conversion. */
static inline v4si vector(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

void func_003880E4(void *self)
{
    M2C_FIELD(self, v4si *, 0) = vector(42.0f, 300.0f, 1.0f, 1.0f);
    func_00387D40(self);
    M2C_FIELD(self, s32 *, 0x9C) = 0;
    M2C_FIELD(self, u8 *, 0xA0) = 0;
    M2C_FIELD(self, u8 *, 0xA1) = 0;
    M2C_FIELD(self, s32 *, 0xA4) = 0;
}
