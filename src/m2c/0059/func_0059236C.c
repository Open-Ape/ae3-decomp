#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00323A38(void *, M2C_UNK);
M2C_UNK genieEntity_create(void *, M2C_UNK);
s32 func_00350B0C(M2C_UNK);

void func_0059236C(void *arg0) {
    func_00323A38(M2C_FIELD(arg0, void **, 0x38), 0);
    if (func_00350B0C(1) != 0) {
        genieEntity_create(M2C_FIELD(arg0, void **, 0x38), 1);
    }
}
