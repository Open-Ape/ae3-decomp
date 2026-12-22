#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004DD1EC(M2C_UNK **);                  /* extern */
extern M2C_UNK **D_00647A5C;
extern s32 D_00647A60;

void func_0020B098(void) {
    D_00647A60 += 1;
    func_004DD1EC(D_00647A5C);
}
