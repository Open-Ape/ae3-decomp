#include "common.h"

s32 func_00271764();
void Octaword_fromText(void *, s32);
s32 func_003713F8();
s32 func_003E5C70();
void func_003E6190(s32, u8);

s32 script_area_get_flag(s32 arg0, s32 arg1) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = func_00271764();
    Octaword_fromText(sp, func_003E5C70(arg1, 1));
    func_003E6190(arg1, func_003713F8(temp_s0, sp));
    return 1;
}
