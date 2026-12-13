#include "common.h"
#include "m2c_macros.h"

void *func_002A8FFC(s32, M2C_UNK *);
extern M2C_UNK D_006F0A70;

void func_002932A0(void *arg0) {
    void *temp_v0;

    temp_v0 = func_002A8FFC(M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x114), &D_006F0A70);
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, f32 *, 0x30) = (f32) (M2C_FIELD(*M2C_FIELD(temp_v0, void ***, 0x88), f32 *, 8) - 1.0f);
        M2C_FIELD(temp_v0, f32 *, 0x2C) = 1.0f;
    }
}
