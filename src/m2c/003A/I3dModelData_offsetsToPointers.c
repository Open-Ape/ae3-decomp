#include "common.h"
#include "m2c_macros.h"

M2C_UNK I3dModelData_setAddressing();

/* Makes a loaded model file usable by turning its offsets into addresses; it always reports success. */
s32 I3dModelData_offsetsToPointers(s32 arg0) {
    I3dModelData_setAddressing(arg0, 1);
    return 0;
}
