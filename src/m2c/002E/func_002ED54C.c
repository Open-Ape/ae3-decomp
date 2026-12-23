#include "common.h"
#include "m2c_macros.h"

s32 func_0025B1E0(s32);
M2C_UNK func_0025B2AC(s32);
M2C_UNK func_002EB964(void *);
M2C_UNK func_002EC028(void *, M2C_UNK *);
M2C_UNK func_002EC0C0(void *);
M2C_UNK func_002ED3DC(void *, M2C_UNK, s32);
s32 (***func_0032161C())(M2C_UNK);
extern M2C_UNK D_00693F30;

void func_002ED54C(void *arg0, s32 arg1) {
    if (func_0025B1E0(arg1) == 0) {
        func_002EC028(arg0, &D_00693F30);
        func_0025B2AC(arg1);
    }
    if (M2C_FIELD(arg0, s32 *, 0x2A8) == 1) {
        M2C_FIELD(arg0, s32 *, 0x2A8) = 0;
    } else {
        func_002ED3DC(arg0, -1, arg1);
    }
    func_002EC0C0(arg0);
    func_002EB964(arg0);
}
