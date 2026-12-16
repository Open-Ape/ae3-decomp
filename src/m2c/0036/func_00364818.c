#include "quadword_pair.h"

extern void *D_00697D4C;
s32 func_0035B0A8(void *self, const QuadwordPair *key);

s32 func_00364818(const void *input)
{
    QuadwordPair key = *(const QuadwordPair *)input;
    return func_0035B0A8(D_00697D4C, &key);
}
