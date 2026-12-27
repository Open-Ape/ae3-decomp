#ifdef VERSION_SCPS_15096
#include "common.h"

extern u8 menuKeys[];

s32 MenuKeys_get(void *, s32);

/* Only in the Japanese version. The later versions have this test inline in TextLabel_isSkipped. */
s32 textButtons_isSkipPressed(void)
{
    return MenuKeys_get(menuKeys, 0) == 9;
}
#endif
