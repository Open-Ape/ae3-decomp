#include "common.h"
#include "m2c_macros.h"

s32 func_0025B1E0(void *);
void func_0025B2AC(void *);
M2C_UNK func_002EC028(s32, void *);
M2C_UNK func_002EC0C0(void *);
M2C_UNK func_002ED3DC(s32, s32, s32);
M2C_UNK func_002EB964(void *);                      /* extern */
extern M2C_UNK D_00693FF0;

void func_002ED5D0(void *arg0, void *arg1) {
    if (func_0025B1E0(arg1) == 0) {
        func_002EC028((s32) arg0, (M2C_FIELD(arg0, s32 *, 0x2A4) * 48) + &D_00693FF0);
        func_0025B2AC(arg1);
    }
    if (M2C_FIELD(arg0, s32 *, 0x2A8) == 2) {
        if (M2C_FIELD(arg0, s32 *, 0x2AC) == M2C_FIELD(arg0, s32 *, 0x2A4)) {
            M2C_FIELD(arg0, s32 *, 0x2A8) = 0;
        } else {
            goto block_8;
        }
    } else {
block_8:
        func_002ED3DC((s32) arg0, -1, (s32) arg1);
    }
    func_002EC0C0(arg0);
    func_002EB964(arg0);
}
