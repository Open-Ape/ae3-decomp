#include "common.h"
#include "m2c_macros.h"

/* matching device: -fno-optimize-sibling-calls keeps the final call before the epilogue. */

typedef int Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
void EntityStateMachine_onTouch(void **, s32, s32, s128);
s32 func_0037A8AC(s32);

static inline s128 point(s128 v)
{
    s128 packed;
    /* matching device: pack the homogeneous coordinate from a scalar. */
    __asm__("ppacw %0,%1,%2" : "=r"(packed) : "r"(0x3F800000), "r"(v));
    s128 zw = (s128)__builtin_mips5900_prot3w((Vec)packed);
    return (s128)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

void RopeEntity_onTouch(void *self, s32 key, s32 unused, s32 id, s128 position)
{
    s128 pos = point(position);

    if (func_0037A8AC(key)) {
        if (id == 120) {
            M2C_FIELD(self, u8 *, 0x4C8) = 1;
        } else if (id == 140) {
            M2C_FIELD(self, u8 *, 0x4C9) = 1;
        } else {
            M2C_FIELD(self, s32 *, 0x4D8) = id - 100;
            if (M2C_FIELD(self, f32 *, 0x2E4) > 0.2f)
                EntityStateMachine_onTouch(M2C_FIELD(self, void ***, 0x280), key, id, pos);
        }
    }
}
