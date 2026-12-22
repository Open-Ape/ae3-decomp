#include "common.h"

void func_001DF1A4(s32 *arg0) {
    s32 i;
    s32 *p = arg0;
    for (i = 255; i >= 0; --i) *p++ = 0xFFFF0000;
    for (i = 0; i < 2; ++i) func_001DF154(arg0, i);
}
