/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for this instruction order. */
#include "common.h"
#include "m2c_macros.h"
typedef float Vec __attribute__((vector_size(16)));
void func_0017E988(void *, f32, f32, f32);
int func_0018B5E8(void *, int);
s32 func_001AE5A0(s32 *, s32);
s128 func_001B04B4(void *, Vec *);
extern u8 D_006ACCC8;
extern f32 D_006D51E0[];
extern s32 D_006D5210[];
extern s8 D_00735068;
extern u8 *D_00735158;

/* Only a2 is read. The two preceding argument types are unknown. */
void func_001B1F1C(u32 unused0, u32 unused1, u8 *self)
{
    Vec pos, axis, target;
    void *p;
    f32 scale;
    if (!D_00735068) {
        D_00735158 = &D_006ACCC8;
        D_00735068 = 1;
    }
    scale = D_006D51E0[func_001AE5A0(D_006D5210, 4)];
    /* matching device: materialize the lane mask here to schedule the scale load before the multiply. */
    int lanes = 15;
    p = M2C_FIELD(self, void **, 0x34);
    axis = M2C_FIELD(p, Vec *, 0x50);
    pos = M2C_FIELD(p, Vec *, 0x40);
    axis = __builtin_mips5900_vmulf(lanes, axis, 100.0f, axis);
    axis = __builtin_mips5900_vmulf(15, axis, scale, axis);
    target = __builtin_mips5900_vadd(15, pos, axis, pos);
    M2C_FIELD(self, s128 *, 0x6E0) = func_001B04B4(self + 0x10, &target);
    M2C_FIELD(self, s8 *, 0x459) = 1;
    M2C_FIELD(self, s32 *, 0x44C) = 2;
    func_0017E988(self + 0x3F0, 100.0f, 0.0f, 10.0f);
    M2C_FIELD(self, f32 *, 0x454) = scale;
    M2C_FIELD(self, s8 *, 0x458) = 0;
    M2C_FIELD(self, u8 ***, 0x468) = &D_00735158;
    func_0018B5E8(self + 0x474, 3);
}
