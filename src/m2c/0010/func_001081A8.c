#include "common.h"

extern u8 D_006B9970[];
extern u8 D_006B9988[];
extern u8 D_006B9990[];
void func_0010E2FC(s32 *, s32, s32);
void func_0010E024(void *, f32, f32, f32, void *, s32, s32, s32);

void func_001081A8(u8 *self, void *owner, s32 *list)
{
    f32 x, y, z;
    func_0010E2FC(list, 0, (s32)D_006B9970);
    x = 5.0f;
    y = -100.0f;
    z = 1000.0f;
    func_0010E024(list, x, y, z, owner, 0, (s32)D_006B9988, (s32)(self + 4));
    func_0010E024(list, x, y, z, owner, 0, (s32)D_006B9990, (s32)(self + 0xC));
}
