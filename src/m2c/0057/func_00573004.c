#include "common.h"
#include "m2c_macros.h"

s32 strcmp();                  /* extern */
M2C_UNK func_00573154();                    /* extern */
M2C_UNK func_005731C8();                    /* extern */
M2C_UNK func_005732DC();                    /* extern */
M2C_UNK func_005733CC();                    /* extern */
extern M2C_UNK D_007080D8;
extern M2C_UNK D_007080E8;
extern M2C_UNK D_007080F0;
extern M2C_UNK D_00708100;

void func_00573004(s32 arg0, s32 arg1, s32 arg2) {
    if (strcmp(arg1, &D_007080D8) == 0) {
        func_00573154(arg0, arg2);
        return;
    }
    if (strcmp(arg1, &D_007080E8) == 0) {
        func_005731C8(arg0, arg2);
        return;
    }
    if (strcmp(arg1, &D_007080F0) == 0) {
        func_005732DC(arg0, arg2);
        return;
    }
    if (strcmp(arg1, &D_00708100) == 0) {
        func_005733CC(arg0, arg2);
    }
}
