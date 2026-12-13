#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004D2F64(s32);                         /* extern */
extern s8 D_006478CC;
extern s32 D_006478D0;

void func_00207924(s32 arg0) {
    D_006478CC = (s8) arg0;
    if (D_006478D0 != 0) {
        func_004D2F64(D_006478D0);
    }
}
