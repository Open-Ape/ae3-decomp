#include "common.h"

extern s32 func_001E4940(void *);

s32 func_001E497C(s32 addr)
{
    void *p = (void *)addr;
    s32 result = 0;
    if (((u8 **)p)[6][0xE4] || func_001E4940(p))
        result = 1;
    return result;
}
