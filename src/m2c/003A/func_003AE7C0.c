#include "common.h"

void func_003AE7C0(u64 *p, u64 x)
{
    p[3] = (p[3] & ~(3ULL << 19)) | (x << 19);
}
