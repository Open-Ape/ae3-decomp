#include "common.h"

/* forwards to func_002601BC; built without sibling calls (jal + epilogue) */
s32 func_002601BC();

s32 func_005131D0(char *p, s32 a1, s32 a2, s32 a3)
{
    return func_002601BC(p + 0x30, a1, a2, a3);
}
