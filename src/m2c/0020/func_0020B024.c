#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_004DD100(M2C_UNK **);                  /* extern */
M2C_UNK func_004DD1EC(M2C_UNK **);                  /* extern */
extern M2C_UNK **D_00647A58;
extern M2C_UNK **D_00647A5C;
extern s32 D_00647A60;
extern M2C_UNK D_006ADD78;

void func_0020B024(void) {
    M2C_UNK **temp_s0;

    temp_s0 = D_00647A5C;
    D_00647A60 += 1;
    if (temp_s0 != NULL) {
        func_004DD1EC(temp_s0);
        D_00647A58 = NULL;
        *temp_s0 = &D_006ADD78;
        func_004DD100(temp_s0);
        func_0041A3B0(temp_s0);
    }
    D_00647A5C = NULL;
}
