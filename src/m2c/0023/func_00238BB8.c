#include "common.h"
#include "m2c_macros.h"

s32 func_004F2BD0(M2C_UNK **);                      /* extern */
M2C_UNK func_004F2C3C(M2C_UNK **);                  /* extern */
extern M2C_UNK **D_006490C0;

void func_00238BB8(void) {
    if (func_004F2BD0(D_006490C0) == 0) {
        return;
    }
    func_004F2C3C(D_006490C0);
}
