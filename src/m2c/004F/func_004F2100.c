#include "common.h"
#include "m2c_macros.h"
typedef struct { s128 a,b; } Pair128;
s32 func_001CEBC4(u8 **, Pair128);
int func_001CEC08();
s32 func_00246F88();
s32 func_004F22A4();
extern M2C_UNK D_00649910;
extern M2C_UNK D_006E89C0;

s32 func_004F2100(s32 arg0, s32 arg1, void *arg2) {
    s32 var_v0;
    void *temp_v0;

    if ((u32) (arg1 - 1) < 2U) {
        u8 **map = (u8 **)func_00246F88(&D_006E89C0, func_001CEC08());
        temp_v0 = (void *)func_001CEBC4(map, ({ Pair128 copy = *(Pair128 *)arg2; copy; }));
        var_v0 = 0;
        if (temp_v0 != NULL) {
            u8 *flag = &M2C_FIELD((M2C_FIELD(temp_v0, s32 *, 0x3B8) + (s32)&D_00649910), u8 *, 0xCC);
            var_v0 = *flag ^ 1;
        }
    } else if (arg1 == 3) {
        var_v0 = func_004F22A4(arg0 + 0x10, arg2);
    } else {
        var_v0 = 1;
    }
    return var_v0;
}
