#include "common.h"
#include "m2c_macros.h"

s32 func_002EB150(void);

void MGSRadarEntity_update(void *arg0) {
    if (func_002EB150() == 2) {
        M2C_FIELD(arg0, s32 *, 0xFC) += 8;
        if (M2C_FIELD(arg0, s32 *, 0xFC) > 128) {
            M2C_FIELD(arg0, s32 *, 0xFC) = 128;
        }
    } else {
        M2C_FIELD(arg0, s32 *, 0xFC) -= 4;
        if (M2C_FIELD(arg0, s32 *, 0xFC) < 32) {
            M2C_FIELD(arg0, s32 *, 0xFC) = 32;
        }
    }
    M2C_FIELD(arg0, s32 *, 0x118)++;
}
