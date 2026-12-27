#include "common.h"
#include "m2c_macros.h"

s32 Sg2StreamVoice_setSampleRate(s64, s32);

/* Pauses a stream by setting its sample rate to 0; returns -1 if it is paused already. */
s32 Sg2ExSt_pause(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0);
    if (temp_t7 != 0x80) {
        M2C_FIELD(arg0, s32 *, 4) = temp_t7;
        M2C_FIELD(arg0, s32 *, 0) = 0x80;
        return Sg2StreamVoice_setSampleRate(M2C_FIELD(arg0, s64 *, 0xA0), 0);
    }
    return -1;
}
