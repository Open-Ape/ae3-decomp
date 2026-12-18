#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));

void func_00253FBC(void *, int, int);
void func_002540E4(void *, u128, u128, u128, f32);
void func_00254280(void *);
void func_00254560(void *, int);
s32 *func_0028A31C(void);
void func_0028A554(void *, int, s32 *, s32 *);

s32 func_005323D8(void *self, void *view)
{
    s32 result = 0;
    /* The two outputs are the integer dimensions passed to func_00253FBC. */
    s32 dim[2];

    if (M2C_FIELD(M2C_FIELD(self, void **, 4), s32 *, 0x28)) {
        func_0028A554(func_0028A31C(), M2C_FIELD(M2C_FIELD(self, void **, 4), s32 *, 0x2C), dim, dim + 1);
        func_00253FBC(view, dim[0], dim[1]);
        /* matching device: access the constant vector lanes. */
        register Vec z asm("vf0");
        void *data = M2C_FIELD(self, void **, 4);
        Vec axis;
        /* matching device: allocate a VU destination before writing all four lanes in two steps. */
        __asm__("" : "=j"(axis));
        axis = __builtin_mips5900_vsub(13, z, z, axis);
        axis = __builtin_mips5900_vaddbc(2, z, z, 8, axis);
        Vec neg = __builtin_mips5900_vsub(15, z, z, z);
        Vec v = __builtin_mips5900_vsub(15, neg, axis, neg);
        func_002540E4(view, M2C_FIELD(data, u128 *, 0), M2C_FIELD(data, u128 *, 0x10), (u128)v, M2C_FIELD(data, f32 *, 0x20));
        func_00254560(view, 0);
        func_00254280(view);
        result = 1;
    }
    return result;
}
