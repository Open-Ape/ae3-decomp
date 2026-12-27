#include "common.h"
#include "m2c_macros.h"

int monkey_MachineGunProcess_updateStep(void *, void *, void *, s32);

int monkey_MachineGunProcess_update(void *arg0, s32 arg1) {
    int result = monkey_MachineGunProcess_updateStep(arg0 + 8, arg0, arg0 + 0x10, arg1);

    if (result != 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 4), s8 *, 0x52) = 0;
    }
    return result;
}
