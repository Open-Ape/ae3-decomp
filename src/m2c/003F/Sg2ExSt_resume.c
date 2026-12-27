#include "common.h"
#include "m2c_macros.h"

s32 Sg2StreamVoice_setSampleRate(s64, s32);

/* Continues a paused stream at its normal speed. */
s32 Sg2ExSt_resume(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = (s32) M2C_FIELD(arg0, s32 *, 4);
    return Sg2StreamVoice_setSampleRate(M2C_FIELD(arg0, s64 *, 0xA0), M2C_FIELD(arg0, s32 *, 0x30));
}
