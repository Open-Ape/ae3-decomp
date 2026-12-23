#include "common.h"

extern s32 memcmp(const void *, const void *, u32);

extern u8 D_006A177C[];
extern u8 *D_006A183C;
extern u8 D_0076DBA8[];

s32 _lf_version(void)
{
    u8 *b = D_006A177C;
    u8 *a = D_0076DBA8;
    s32 ret = 0;

    if (memcmp(a, b, 4) != 0 && memcmp(a, D_006A183C, 4) != 0) {
        ret = memcmp(b, D_006A183C, 4) != 0;
    }
    return ret;
}
