#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
extern M2C_UNK D_006AD9F8;

void *func_00207AFC(void *arg0) {
    void *temp_v0;

    temp_v0 = _Znwj(0x14);
    M2C_FIELD(temp_v0, s8 *, 0x10) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006AD9F8;
    M2C_FIELD(temp_v0, s8 *, 8) = 0;
    M2C_FIELD(temp_v0, f32 *, 0xC) = -1.0f;
    M2C_FIELD(temp_v0, void **, 4) = arg0;
    return temp_v0;
}
