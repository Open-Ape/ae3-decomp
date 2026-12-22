#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003F7590();                 /* extern */
s32 func_004027E8();                             /* extern */
M2C_UNK func_00403BA8(); /* extern */
extern M2C_UNK D_00727480;
extern M2C_UNK D_007274F0;
extern M2C_UNK D_00727508;
extern M2C_UNK D_00727528;
extern s32 (*D_0072C610)(void *, s32, s32, s32);

s32 Sg2ExStAdpcmPlay(void *arg0) {
    s32 var_s1;

    var_s1 = 0;
    if (M2C_FIELD(arg0, s32 *, 0) == 8) {
        func_00403BA8(&D_00727480, 0x325, &D_007274F0, &D_00727508);
        M2C_FIELD(arg0, s32 *, 0) = 0x10;
        var_s1 = func_004027E8(M2C_FIELD(arg0, s64 *, 0xA0));
        func_003F74B8(arg0);
        func_003F7590(arg0, M2C_FIELD(arg0, s32 *, 0x2CC));
    } else {
        M2C_FIELD(arg0, s32 *, 8) = (s32) (M2C_FIELD(arg0, s32 *, 8) | 4);
        func_00403BA8(&D_00727480, 0x32E, &D_007274F0, &D_00727528);
    }
    return var_s1;
}
