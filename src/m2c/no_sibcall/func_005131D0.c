#include "common.h"

/* forwards to func_002601BC; built without sibling calls (jal + epilogue) */
s32 func_002601BC(void *, s32 *, f32);

s32 func_005131D0(char *p, s32 *value, f32 time)
{
    return func_002601BC(p + 0x30, value, time);
}
