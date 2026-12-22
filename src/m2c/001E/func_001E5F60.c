#include "common.h"

s32 func_001DFC88();                                /* extern */
extern s32 D_006354CC;

s32 func_001E5F60(s32 arg0, s32 arg1) {
    s32 code = (u16)arg1;
    if (D_006354CC == 14 && code == 0x2D) return 0x2010;
    if (code == 0xFF5E) return 0x301C;
    if (code == 0xD7 && func_001DFC88() != 2) code = 0xFF38;
    return code;
}
