#include "common.h"

void func_00332428(void *, s32);
void func_00345520(void *, f32);
s32 func_00343800(void *);
s32 func_0033E930(void *, s32, f32, f32);
s32 func_0033CD88(void *, s32);
s32 func_0033CE9C(void *, u8);

s32 func_0033F318(u8 *self, s32 mode, u8 kind)
{
    f32 one = 1.0f;

    func_00332428(self + 0x2E8, 0);
    *(s32 *)(self + 0x8B8) = 3;
    *(f32 *)(self + 0x8C0) = one;
    func_00345520(self, 0.0f);
    if (self[0x851] != 0)
        return 0;
    if (func_00343800(self))
        return func_0033E930(self, 1, one, *(f32 *)(self + 0x24C));
    if (self[0x850] != 0)
        return func_0033CE9C(self, kind);
    return func_0033CD88(self, mode);
}
