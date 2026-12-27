#include "common.h"
#include "m2c_macros.h"

/* Splits a time in seconds into the five digits of the display: minutes, seconds and hundredths, at most 9:59.99. */
void CarLapTimer_splitTime(void *arg0, f32 fparg0) {
    f32 temp_f12;
    s32 var_t4;
    s32 var_t5;
    s32 var_t6;

    var_t6 = (s32) (fparg0 * 0.016666666f);
    temp_f12 = fparg0 - ((f32) var_t6 * 60.0f);
    var_t5 = (s32) temp_f12;
    var_t4 = (s32) ((temp_f12 - (f32) var_t5) * 100.0f);
    if (var_t6 >= 0xA) {
        var_t6 = 9;
        var_t5 = 0x3B;
        var_t4 = 0x63;
    }
    M2C_FIELD(arg0, s32 *, 0x7C) = var_t6;
    M2C_FIELD(arg0, s32 *, 0x74) = (s32) (var_t5 % 10);
    M2C_FIELD(arg0, s32 *, 0x78) = (s32) (var_t5 / 10);
    M2C_FIELD(arg0, s32 *, 0x70) = (s32) (var_t4 / 10);
    M2C_FIELD(arg0, s32 *, 0x6C) = (s32) (var_t4 % 10);
}
