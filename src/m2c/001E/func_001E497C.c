#include "common.h"

extern s32 func_001E4940(void *);

s32 func_001E497C(s32 addr)
{
    void *p = (void *)addr;
    s32 result = 0;
#ifdef VERSION_SCPS_15096
    if (((u8 **)p)[6][0xD4] || func_001E4940(p))
#else
    if (((u8 **)p)[6][0xE4] || func_001E4940(p))
#endif
        result = 1;
    return result;
}
