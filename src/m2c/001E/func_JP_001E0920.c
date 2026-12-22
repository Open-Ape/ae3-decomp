#ifdef VERSION_SCPS_15096
#include "common.h"

extern u8 D_00699D38[];

s32 func_0038AA78(void *, s32); /* extern */

/* Only in the Japanese version. The later versions have this test inline in func_001E4940. */
s32 func_JP_001E0920(void)
{
    return func_0038AA78(D_00699D38, 0) == 9;
}
#endif
