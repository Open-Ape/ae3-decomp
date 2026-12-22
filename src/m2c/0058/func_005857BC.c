#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00332734();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern s32 D_00697130;
extern M2C_UNK D_006B1E90;

void func_005857BC(M2C_UNK **arg0) {
    *arg0 = &D_006B1E90;
    D_00697130 = 0;
    func_00332734(arg0);
    func_0041A3B0(arg0);
}
