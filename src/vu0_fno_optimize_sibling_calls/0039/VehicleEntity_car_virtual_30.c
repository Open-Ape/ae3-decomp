/* matching device: -mvu0-use-vf1-vf31 for the transform and
 * -fno-optimize-sibling-calls to retain the common return path. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

s32 func_001651E4(void *);
void func_0016525C(u16 *, s32);
void func_0020BC3C(void **, s32, f32);
void func_00288530(s32);
void func_002A8D84(void *);
s32 func_003216BC(void);
void func_00394F6C(s32);
void func_0039FCE4(void *);
void func_003A5FF4(void *);
void func_003A6A98(s32, s128);
f32 func_004748AC(s128, s128);
extern s128 D_0071E950;

static inline s128 clearY(s128 value)
{
    s128 low;
    /* matching device: pair X with floating-point zero before restoring Z and W. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(0.0f), "r"(value));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(value, value), low);
}

/* The four aligned columns are weighted by the corresponding input lanes. */
static inline s128 transform(void *self, s128 vector)
{
    Vec v = (Vec)vector;
    Vec x = (Vec)M2C_FIELD(self, s128 *, 0x930);
    Vec y = (Vec)M2C_FIELD(self, s128 *, 0x940);
    Vec z = (Vec)M2C_FIELD(self, s128 *, 0x950);
    Vec w = (Vec)M2C_FIELD(self, s128 *, 0x960);
    Vec acc = __builtin_mips5900_vmulbc(15, x, v, 1, x);
    acc = __builtin_mips5900_vmaddbc(15, acc, y, v, 2, y);
    acc = __builtin_mips5900_vmaddbc(15, acc, z, v, 4, z);
    return (s128)__builtin_mips5900_vmaddbc(15, acc, w, v, 8, w);
}

void VehicleEntity_car_virtual_30(void *self)
{
    void **manager;
    void **item;
    void *first, *second;
    s128 v;

    M2C_FIELD(self, s8 *, 0xA24) = 0;
    M2C_FIELD(self, s32 *, 0xA28) = 1;
    M2C_FIELD(self, f32 *, 0xA34) = 1.0f;
    manager = (void **)func_003216BC();
    if (manager) {
        item = M2C_FIELD(*manager, void **(**)(void **, s128), 0x18)(manager, D_0071E950);
        if (item)
            M2C_FIELD(*item, void (**)(void **), 0x18)(item);
        func_0020BC3C(manager, 0, 2.0f);
    }

    if (M2C_FIELD(self, f32 *, 0x60) > 0.0f && M2C_FIELD(self, u8 *, 0x9B3)) {
        s128 horizontal = clearY(M2C_FIELD(self, s128 *, 0x870));
        if (__builtin_sqrtf(func_004748AC(horizontal, horizontal)) * 0.35999995f > 30.0f)
            func_0039FCE4(self + 0xD00);
    }

    v = M2C_FIELD(self, s128 *, 0xCC0);
    first = self + 0xC10;
    func_003A6A98((s32)self, transform(self, v));
    func_003A5FF4(self);
    func_00394F6C((s32)self);
    func_002A8D84(self + 0xA3C);
    func_00288530(0x18);
    if (func_001651E4(first))
        func_0016525C(first, 3);
    second = self + 0xC14;
    if (func_001651E4(second))
        func_0016525C(second, 3);
}
