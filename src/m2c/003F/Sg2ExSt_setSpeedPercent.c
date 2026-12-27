#include "common.h"
#include "m2c_macros.h"

s32 Sg2StreamVoice_setSampleRate(s64, s32);

/* Sets the playing speed of a stream in percent of its own sample rate; 0 makes it stand still. */
s32 Sg2ExSt_setSpeedPercent(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x2CC) = arg1;
    if (M2C_FIELD(arg0, s32 *, 0) >= 0x10) {
        return Sg2StreamVoice_setSampleRate(M2C_FIELD(arg0, s64 *, 0xA0), (s32) (M2C_FIELD(arg0, s32 *, 0x30) * arg1) / 100);
    }
    return -1;
}
