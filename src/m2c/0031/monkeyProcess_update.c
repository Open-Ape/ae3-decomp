#include "common.h"

extern s32 D_00696C98;

s32 monkeyProcess_update(void **obj, int arg)
{
    s32 result;
    D_00696C98++;
    result = (*(s32 (**)(void *, int))((char *)*obj + 0x14))(obj, arg);
    D_00696C98--;
    return result;
}
