#include "common.h"

s32 memcmp(const void *a, const void *b, u32 n);
extern u8 D_006A177C[];
extern u8 D_0076D6E8[];
extern u8 *D_006A1830;

s32 _fs_version(void)
{
    u8 *b = D_006A177C;
    u8 *a = D_0076D6E8;
    s32 r = 0;

    if (memcmp(a, b, 4) != 0 && memcmp(a, D_006A1830, 4) != 0) {
        r = memcmp(b, D_006A1830, 4) != 0;
    }
    return r;
}
