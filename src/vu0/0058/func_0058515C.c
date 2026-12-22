/* matching device: -mvu0-use-vf1-vf31 enables the vector multiply and add. */
#include "common.h"
#include "m2c_macros.h"
#include "random_range.h"

typedef float Vec __attribute__((vector_size(16)));
void func_0033C2B4(void *);
s32 func_00350970(void);
void func_00354A18(void *, f32);
void func_00354AEC(void *, s128, s128, f32, f32, f32);

/* matching device: transfer the bits of -8.0f to the X lane used by vmulx. */
static inline Vec ScaleX(void)
{
    Vec scale;
    __asm__("qmtc2 %1,%0" : "=j"(scale) : "r"(0xC1000000U));
    return scale;
}

/* The same steps in both forms. The later versions load the direction before the position, which takes the devices. */
#ifdef VERSION_SCPS_15096
void func_0058515C(void *self)
{
    if (func_00350970() == 1) {
        void *object = M2C_FIELD(self, void **, 0x34);
        if (M2C_FIELD(object, void **, 8) == NULL) {
            void *body = M2C_FIELD(self, void **, 4);
            s128 position = M2C_FIELD(body, s128 *, 0x5C0);
            s128 packed = M2C_FIELD(body, s128 *, 0xE0);
            Vec direction = (Vec)packed;
            Vec offset = __builtin_mips5900_vmulf(15, direction, -8.0f, direction);
            Vec point = __builtin_mips5900_vadd(15, (Vec)position, offset, offset);
            func_0033C2B4(object);
            void *handle = M2C_FIELD(object, void **, 8);
            func_00354AEC(handle, position, (s128)point, 1.2f, randomRange(15.0f, 22.0f), -50.0f);
            func_00354A18(handle, 1.0f);
            /* matching device: keep the final call before the shared epilogue. */
            __asm__ volatile("");
        }
    }
}
#else
void func_0058515C(void *self)
{
    if (func_00350970() == 1) {
        void *object = M2C_FIELD(self, void **, 0x34);
        void *previous = M2C_FIELD(object, void **, 8);
        /* matching device: stage a0 before branching while retaining object for the reload. */
        register void *receiver asm("a0") = object;
        if (previous == NULL) {
            void *body = M2C_FIELD(self, void **, 4);
            s128 position = M2C_FIELD(body, s128 *, 0x5C0);
            /* matching device: use s0 for the packed direction before transferring it to VU0. */
            register s128 packed asm("s0") = M2C_FIELD(body, s128 *, 0xE0);
            __asm__("" : "+r"(packed));
            Vec direction = (Vec)packed;
            /* matching device: separate vector loads from the multiply. */
            __asm__ volatile("");
            Vec offset = __builtin_mips5900_vmulbc(15, direction, ScaleX(), 1, direction);
            s128 point = (s128)__builtin_mips5900_vadd(15, (Vec)position, offset, (Vec)position);
            func_0033C2B4(receiver);
            void *handle = M2C_FIELD(object, void **, 8);
            func_00354AEC(handle, position, point, 1.2f, randomRange(15.0f, 22.0f), -50.0f);
            func_00354A18(handle, 1.0f);
            /* matching device: keep the final call before the shared epilogue. */
            __asm__ volatile("");
        }
    }
}
#endif
