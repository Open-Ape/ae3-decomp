/* matching device: -Os -G0 -fforce-addr preserves register allocation and scheduling. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

static inline s32 equal128(u128 a, u128 b)
{
    Words cmp = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)cmp);
    s64 inverted;
    s32 result;
    /* matching device: invert the packed word with zero as the first operand. */
    __asm__("nor %0,$0,%1" : "=r"(inverted) : "r"(packed));
    /* matching device: turn the inverted comparison into a separate predicate. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(inverted));
    return result;
}

/* A name occupies two quadwords, compared one half at a time. */
struct Name {
    u128 lo, hi;
    bool empty() const { return equal128(lo, 0) && equal128(hi, 0); }
};

struct Target {
    u8 pad[0xFC];
    s32 handle;
};
struct Object {
    u8 pad[0x80];
    Target *target;
    u8 gap[0x6C];
    Name key;
    f32 value;
};

extern "C" {
extern const Name D_0073FD10;
void func_0023C3D8(s32, s32);
void func_0023C898(void *, f32);
f32 func_0037A6E4(f32 *);

void func_00524E64(Object *self)
{
    s32 handle = self->target->handle;
    if (handle) {
        self->value = 0.0f;
        self->key = D_0073FD10;
        if (!self->key.empty()) {
            func_0023C3D8(handle, (s32)&self->key);
            func_0023C898((void *)handle, func_0037A6E4(&self->value));
        }
    }
}
}
