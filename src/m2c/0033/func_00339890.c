#include "common.h"

s32 func_003439A0(void *, s32);
s32 func_0020BA94(void);
void *func_0032176C(void);
s32 func_003A5C28(void);
s32 **func_004F05E8(s32);
void func_002B3DF0(void *, s32);

s32 func_00339890(u8 *self)
{
    s32 state;
    void *current;

    if (!func_003439A0(self, 26))
        goto fail;
    if (self[0x47A])
        goto fail;
    if (*(s32 *)(*(u8 **)(self + 4) + 0x10) == 3)
        goto fail;
    current = (void *)func_0020BA94();
    if (current != func_0032176C()) {
        state = *(s32 *)(self + 0x840);
        if (state == 14 || state == 17 || state == 21 || state == 22 || state == 7 || state == 10)
            goto success;
        if (state == 41 && !*(s32 *)((u8 *)func_003A5C28() + 0x58))
            goto fail;
        func_002B3DF0(func_004F05E8(0), 1);
    }
fail:
    return 0;
success:
    return 1;
}
