#include "common.h"
#include "m2c_macros.h"
s32 flags_setInStage();

void VFix_onFirstUpdate(void *arg0) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x14);
    (*M2C_FIELD(temp_a0, void (***)(void *, M2C_UNK), 0x5C))(temp_a0 + 0x5C, 1);
    flags_setInStage(M2C_FIELD(arg0, void **, 0x14) + 0x10, 1);
}
