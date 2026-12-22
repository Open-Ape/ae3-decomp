#include "common.h"
#include "m2c_macros.h"

s32 func_0025B1E0(s32);                             /* extern */
M2C_UNK func_0025B2AC(s32);                         /* extern */
M2C_UNK func_002EB964(s32);                         /* extern */
M2C_UNK func_002EC028(s32, M2C_UNK *);              /* extern */
M2C_UNK func_002ED3DC(s32, s32, s32);               /* extern */
extern M2C_UNK D_00693F30;

void func_002ED4E8(s32 arg0, s32 arg1) {
    if (func_0025B1E0(arg1) == 0) {
        func_002EC028(arg0, &D_00693F30);
        func_0025B2AC(arg1);
    }
    func_002ED3DC(arg0, -1, arg1);
    func_002EB964(arg0);
}
