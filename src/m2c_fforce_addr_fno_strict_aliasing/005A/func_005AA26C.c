/* matching device: -fforce-addr -fno-strict-aliasing preserves instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"

typedef struct State State;
s32 func_0026F8D8(void *);
State *func_0033CD88(void *, s32);
void *func_00344D90(void *);

/* matching device: preserve the single-precision minimum instruction. */
static inline f32 Minimum(f32 a, f32 b)
{
    f32 r;
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline int BelowLimit(void *self, f32 fraction, s32 limit)
{
    return M2C_FIELD(self, s32 *, 0x38) + (s32)fraction < limit;
}

State *func_005AA26C(void *self)
{
    f32 value, step;
    s32 limit;
    /* matching device: keep the result live in t6 across the shared epilogue. */
    register State *result asm("t6");
    s32 done = 0;
    void *owner = M2C_FIELD(self, void **, 0x20);
    /* matching device: finish loading the owner before clearing its fields. */
    __asm__("" : "+r"(owner));
    limit = M2C_FIELD(self, s32 *, 0x34);
    M2C_FIELD(owner, s32 *, 0x204) = 0;
    M2C_FIELD(owner, s128 *, 0x210) = 0;
    M2C_FIELD(owner, s32 *, 0x200) = 0;
    M2C_FIELD(owner, s128 *, 0x230) = 0;
    M2C_FIELD(owner, s128 *, 0x220) = 0;
    if (limit != 0)
        done = BelowLimit(self, M2C_FIELD(self, f32 *, 0x3C), limit) == 0;
    if (done & 0xFF) {
        result = func_0033CD88(owner, 6);
        __asm__ volatile("" : : "r"(result));
    } else {
        void *obj;
        step = (f32)func_0026F8D8(self + 0x34);
        value = M2C_FIELD(self, f32 *, 0x44) * 0.9f;
        M2C_FIELD(self, f32 *, 0x44) = value;
        M2C_FIELD(self, f32 *, 0x44) = Minimum(value + step * 0.5f, 2.0f);
        obj = func_00344D90(owner);
        result = NULL;
        M2C_FIELD(M2C_FIELD(M2C_FIELD(obj, void **, 8), void **, 0x148), f32 *, 0x34) =
            M2C_FIELD(self, f32 *, 0x44) + 1.0f;
    }
    return result;
}
