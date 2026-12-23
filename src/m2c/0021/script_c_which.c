#include "common.h"
#include "m2c_macros.h"

void Octaword_fromText(void *, void *);
s32 func_003736AC(void *, s32, s32);
M2C_UNK *func_003E5C70();
s32 func_003E5DB0();
void func_003E61B8(s32, s32);

s32 script_c_which(s32 arg0) {
    u8 sp[0x20];
    s32 temp_s1;

    Octaword_fromText(sp, func_003E5C70(arg0, 1));
    temp_s1 = func_003E5DB0(arg0, 2);
    func_003E61B8(arg0, func_003736AC(sp, temp_s1, func_003E5DB0(arg0, 3)));
    return 1;
}
