#include "common.h"
#include "m2c_macros.h"

s32 func_0043FBA0();                                /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
s32 func_003FBCE8(); /* static */
extern s32 (*D_0072C610)(void *, s32, s32, s32);
extern M2C_UNK (*D_00746E40)();
extern M2C_UNK D_00746EC0;

s32 func_003F6768(s32 arg0) {
    s32 temp_a2;
    s32 temp_s0;
    s32 temp_s2;
    s32 temp_s4;
    s32 temp_t6;
    void *temp_s1;

    temp_s4 = func_0043FBA0();
    temp_s1 = (u8 *)&D_00746EC0 + arg0 * 0x18;
    temp_s2 = (s32) (M2C_FIELD(temp_s1, s16 *, 0xC) * 0x7FFF) / 127;
    temp_s0 = (s32) (M2C_FIELD(temp_s1, s16 *, 0xE) * 0x7FFF) / 127;
    func_003FBCE8(0xB, arg0, M2C_FIELD(temp_s1, s32 *, 8), 0);
    func_003FBCE8(0x10, arg0, M2C_FIELD(temp_s1, s32 *, 0x14), 0);
    func_003FBCE8(0xF, arg0, M2C_FIELD(temp_s1, s32 *, 0x10), 0);
    func_003FBCE8(0xE, arg0, temp_s2, temp_s0);
    temp_t6 = M2C_FIELD(temp_s1, s32 *, 4);
    temp_a2 = temp_t6 & ~0x100;
    M2C_FIELD(temp_s1, s32 *, 4) = temp_a2;
    func_003FBCE8((temp_t6 & 0x100) ? 0xD : 0xC, arg0, temp_a2, 0);
    if (temp_s4 != 0) {
        func_0043FBF0();
    }
    return 0;
}
