#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

/* the game's Splat(x) vector helper: an asm ppacw pair and a builtin ppacw */
static inline u128 Splat(f32 x)
{
    v4si pair;
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(x), "r"(x));
    return (u128)__builtin_mips5900_ppacw(pair, pair);
}

typedef struct {
    u8 pad[0x80];
    u128 q;
} Obj;

/* Clears a physics vector when constructing the triangle used for a casing or magazine. */
void SoftTriangle_construct(Obj *self) {
    s32 i = 2;
    while (i--) {
    }
    self->q = Splat(0.0f);
}
