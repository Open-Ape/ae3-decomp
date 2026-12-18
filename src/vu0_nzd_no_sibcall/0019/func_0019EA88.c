/* matching device: use VU0 scalar multiplies, omit the divide check for 3 and retain the call epilogue. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
s128 func_0021B458(s32, s32);
Vec func_0021B468(s32);
s32 func_0018B5E8(void *, s32);

/* The owner, handle and triangle index are inferred from the calls and modulo-three indexing. */
void func_0019EA88(void *self, void *arg1, u8 unused, s32 index)
{
    Vec point;
    Vec other;
    s32 handle;
    void **obj;
    void *owner;

    obj = M2C_FIELD(M2C_FIELD(self, void **, 4), void ***, 4);
    if (M2C_FIELD(*obj, s32 (**)(void **), 8)(obj) == 10) {
        owner = M2C_FIELD(self, void **, 4);
        /* matching device: read the callback table separately from its receiver. */
        void **part = M2C_FIELD(owner, void **volatile *, 0x65C);
        if (M2C_FIELD(*part, s32 (**)(void **), 8)(M2C_FIELD(owner, void ***, 0x65C)) == 2) {
            func_0018B5E8(M2C_FIELD(self, void **, 4) + 0x474, 2);
            return;
        }
    }

    handle = M2C_FIELD(arg1, s32 *, 0x10);
    /* matching device: keep the scalar in s2 across both vector calls. */
    register f32 half asm("s2") = 0.5f;

    point = (Vec)func_0021B458(handle, (index + 1) % 3);
    other = (Vec)func_0021B458(handle, (index + 2) % 3);
    /* matching device: finish the second point in a general register before the VU transfer. */
    asm("" : "+r"(other));
    point = __builtin_mips5900_vadd(15, point, other, point);
    point = __builtin_mips5900_vmulf(15, point, half, point);
    other = func_0021B468(handle);
    point = __builtin_mips5900_vadd(15, point, other, point);
    M2C_FIELD(M2C_FIELD(self, void **, 4), Vec *, 0x6D0) = __builtin_mips5900_vmulf(15, point, half, point);
}
