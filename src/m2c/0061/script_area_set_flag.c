#include "common.h"
#include "m2c_macros.h"
s32 func_00271764();
void Octaword_fromText(void *, const char *);
void func_00371424(s32, void *, s32);
s32 lua_toboolean(s32, M2C_UNK);
const char *lua_tostring(s32, M2C_UNK);
s32 lua_type(s32, M2C_UNK);

s32 script_area_set_flag(s32 arg0, s32 arg1) {
    /* matching device: align the local storage for quadword accesses. */
    u8 sp[0x30] __attribute__((aligned(16)));
    const char *temp_v0;
    s32 temp_s1;

    temp_v0 = lua_tostring(arg1, 1);
    M2C_FIELD(sp, u8 *, 0x0) = 1;
    if (lua_type(arg1, 2) == 1) {
        M2C_FIELD(sp, u8 *, 0x0) = lua_toboolean(arg1, 2) != 0;
    }
    temp_s1 = func_00271764();
    Octaword_fromText((sp + 0x10), temp_v0);
    int value = M2C_FIELD(sp, u8 *, 0x0);
    func_00371424(temp_s1, (sp + 0x10), (value & 1));
    return 0;
}
