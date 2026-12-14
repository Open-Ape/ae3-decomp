#include "common.h"

extern s32 func_0038E4E0(void **, s32);

f32 func_0038F340(void **model, s32 index)
{
    u8 *element = (u8 *)func_0038E4E0(model, index);
    return *(f32 *)(element + 0x74);
}
