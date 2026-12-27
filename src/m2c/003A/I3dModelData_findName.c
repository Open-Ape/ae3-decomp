#include "common.h"
#include "m2c_macros.h"

/* Searches the separate name list of a model; the index found, or -1, is left as the result. */
void I3dModelData_findName(void *arg0, s32 arg1) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0x10);
    i3d_findName(M2C_FIELD(temp_t7, s32 **, 0x18), M2C_FIELD(temp_t7, u16 *, 0x2C), arg1);
}
