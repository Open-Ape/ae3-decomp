#include "common.h"
#include "m2c_macros.h"

void Octaword_fromText(void *, void *);
void *_Znwj(u32);
extern M2C_UNK D_006B0318;

void *func_002A7C5C(void *arg0, void *arg1, s32 arg2, u8 arg3) {
    void *temp_v0;

    temp_v0 = _Znwj(0x60);
    M2C_FIELD(temp_v0, s8 *, 4) = 0;
    M2C_FIELD(temp_v0, s8 *, 5) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B0318;
    Octaword_fromText(temp_v0 + 0x10, arg0);
    Octaword_fromText(temp_v0 + 0x30, arg1);
    M2C_FIELD(temp_v0, s32 *, 0x50) = arg2;
    M2C_FIELD(temp_v0, s8 *, 0x54) = (s8) (arg3);
    M2C_FIELD(temp_v0, s32 *, 0x58) = 0;
    return temp_v0;
}
