#include "common.h"

extern f32 D_00635488;
s32 func_0018B5E8(void *, s32);

s32 func_001A4364(u8 *self, void *other)
{
    u8 *obj = *(u8 **)(self + 4);
    f32 target = *(f32 *)(obj + 0x6F4);
    f32 current = *(f32 *)(obj + 0x6E0);
    if (current != target) {
        if (current < target) {
            current += D_00635488 * 12.566371f;
            if (current > target) {
                current = target;
                *(f32 *)(obj + 0x6F4) = target - 3.1415927f;
                func_0018B5E8(obj + 0x638, 3);
                func_0018B5E8(other, 2);
            }
        } else {
            current -= D_00635488 * 12.566371f;
            if (current < target) {
                current = target;
                *(f32 *)(obj + 0x6F4) = target + 3.1415927f;
                func_0018B5E8(obj + 0x638, 3);
                func_0018B5E8(other, 2);
            }
        }
        u8 *out = *(u8 **)(self + 4);
        *(f32 *)(out + 0x6E0) = current;
        *(f32 *)(out + 0x6EC) = 3.1415927f;
    }
    return 0;
}
