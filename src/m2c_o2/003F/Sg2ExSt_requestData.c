#include "common.h"
#include "m2c_macros.h"
s32 Sg2ExSt_getPlayPosition(void *, s32);
void Sg2ExSt_queueCommand(void *, int, s32, s32);

/* Requests new data for the part of the buffer that has been played, and handles the end or the repetition of the
 * stream. */
void Sg2ExSt_requestData(void *arg0) {
    s32 temp_t4;
    s32 temp_t5;
    s32 temp_t7;
    s32 temp_v0;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    void *var_s0;

    var_s0 = arg0;
    if (M2C_FIELD(arg0, s32 *, 0) == 0x10) {
        temp_v0 = Sg2ExSt_getPlayPosition(arg0, 0);
        temp_t4 = M2C_FIELD(var_s0, s32 *, 0x2D4);
        var_s2 = temp_v0;
        if (temp_v0 != temp_t4) {
            var_s1 = temp_v0 - temp_t4;
            if (temp_t4 >= temp_v0) {
                var_s1 = M2C_FIELD(var_s0, s32 *, 0x234) - temp_t4;
            }
            temp_t5 = M2C_FIELD(var_s0, s32 *, 0x248);
            temp_t7 = M2C_FIELD(var_s0, s32 *, 0x244);
            var_s3 = (temp_t5 + var_s1) - temp_t7;
            var_s1 = (var_s3 >= 0) ? (temp_t7 - temp_t5) : var_s1;
            if (var_s1 > 0) {
                Sg2ExSt_queueCommand(var_s0, 1, M2C_FIELD(var_s0, s32 *, 0x230) + temp_t4, var_s1);
            }
            if (var_s3 >= 0) {
                if (M2C_FIELD(var_s0, s32 *, 0x34) != 0) {
                    M2C_FIELD(var_s0, s32 *, 0) = 0x20;
                    if (!(M2C_FIELD(var_s0, s32 *, 8) & 1)) {
                        Sg2ExSt_queueCommand(var_s0, 2, M2C_FIELD(var_s0, s32 *, 0x240), 0);
                    }
                    Sg2ExSt_queueCommand(var_s0, 1, M2C_FIELD(var_s0, s32 *, 0x230) + M2C_FIELD(var_s0, s32 *, 0x2D4) + var_s1, var_s3);
                } else {
                    M2C_FIELD(var_s0, s32 *, 0) = 0x40;
                }
            }
            M2C_FIELD(var_s0, s32 *, 0x2D4) = (s32) ((M2C_FIELD(var_s0, s32 *, 0x2D4) < var_s2) ? var_s2 : 0);
        }
    }
}
