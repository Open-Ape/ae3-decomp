#include "common.h"

s32 func_001B446C(void *, void *, u128, s32);

s32 EnemyEntity_zak_zou_nrm_getMatrix(u8 *self, u128 v, s32 x)
{
    void *a = self + 0xA0;
    void *b = self + 0xB0;
    return func_001B446C(b, a, v, x);
}

