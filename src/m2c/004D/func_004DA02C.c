#include "common.h"
#include "m2c_macros.h"

s32 strcmp();                  /* extern */
M2C_UNK func_004DA1AC();                    /* extern */
M2C_UNK func_004DA374();                    /* extern */
M2C_UNK func_004DA45C();                    /* extern */
M2C_UNK func_004DA54C();                    /* extern */
extern M2C_UNK D_006DFC08;
extern M2C_UNK D_006DFC10;
extern M2C_UNK D_006DFC20;
extern M2C_UNK D_006DFC28;

void func_004DA02C(s32 arg0, s32 arg1, s32 arg2) {
    if (strcmp(arg1, &D_006DFC08) == 0) {
        func_004DA1AC(arg0, arg2);
        return;
    }
    if (strcmp(arg1, &D_006DFC10) == 0) {
        func_004DA374(arg0, arg2);
        return;
    }
    if (strcmp(arg1, &D_006DFC20) == 0) {
        func_004DA45C(arg0, arg2);
        return;
    }
    if (strcmp(arg1, &D_006DFC28) == 0) {
        func_004DA54C(arg0, arg2);
    }
}
