#include "common.h"

void func_001B446C(void *, void *, u128, s32);

void func_004B3C08(u8 *self, u128 v, s32 x)
{
    void *a = self + 0xA0;
    void *b = self + 0xB0;
    func_001B446C(b, a, v, x);
}

