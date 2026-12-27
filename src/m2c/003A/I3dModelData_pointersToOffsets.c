#include "common.h"
#include "m2c_macros.h"

M2C_UNK I3dModelData_setAddressing();

/* Turns the addresses in a model file back into offsets, the state before loading; it always reports success. The game
 * never uses it. */
s32 I3dModelData_pointersToOffsets(s32 arg0) {
    I3dModelData_setAddressing(arg0, 0);
    return 0;
}
