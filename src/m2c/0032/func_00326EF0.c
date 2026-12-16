#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
extern s32 D_006B1D48;
extern const s128 D_0070A1C0;
typedef struct { void *a; void *b; } StateCopy;
extern const StateCopy D_0070A1D0;

void *func_00326EF0(void *arg0) {
    void *temp_v0;

    temp_v0 = _Znwj(0x40);
    M2C_FIELD(temp_v0, s128 *, 0x10) = (s128) D_0070A1C0;
    M2C_FIELD(temp_v0, s32 *, 0x20) = (s32) M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(temp_v0, s32 *, 0x24) = 0;
    M2C_FIELD(temp_v0, _Bool *, 0x28) = 0;
    M2C_FIELD(temp_v0, _Bool *, 0x29) = 0;
    M2C_FIELD(temp_v0, _Bool *, 0x2A) = 0;
    M2C_FIELD(temp_v0, void **, 0) = &D_006B1D48;
    M2C_FIELD(temp_v0, void **, 0x2C) = arg0;
    M2C_FIELD(temp_v0, StateCopy *, 0x30) = D_0070A1D0;

    return temp_v0;
}
