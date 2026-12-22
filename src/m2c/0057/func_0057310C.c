#include "common.h"
#include "m2c_macros.h"

s32 strcmp(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_00573488(s32);                         /* extern */
extern M2C_UNK D_007080D8;

void func_0057310C(s32 arg0, s32 arg1) {
    if (strcmp(arg1, &D_007080D8) == 0) {
        func_00573488(arg0);
    }
}
