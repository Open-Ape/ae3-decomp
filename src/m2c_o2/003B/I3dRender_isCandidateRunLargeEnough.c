#include "common.h"
#include "m2c_macros.h"

/* Tells whether a block of texture memory and its direct neighbours that may be replaced are together large enough. */
s32 I3dRender_isCandidateRunLargeEnough(s32 arg0, void *arg1, s32 arg2) {
    s32 temp_a0;
    s32 var_t4;
    s32 var_v0;
    void *var_a1;
    void *var_t5;

    temp_a0 = arg0 + 0x6868;
    var_t4 = 0;
    var_t5 = arg1;
    if (arg1 != temp_a0) {
        if (M2C_FIELD(arg1, s32 *, 0x20) & 0x1000) {
loop_2:
            var_t4 += M2C_FIELD(var_t5, s32 *, 0x2C);
            var_v0 = 1;
            if (var_t4 < arg2) {
                var_t5 = M2C_FIELD(var_t5, void **, 4);
                if (var_t5 != temp_a0) {
                    if (!(M2C_FIELD(var_t5, s32 *, 0x20) & 0x1000)) {
                        goto block_5;
                    }
                    goto loop_2;
                }
                goto block_5;
            }
        } else {
            goto block_5;
        }
    } else {
block_5:
        var_a1 = M2C_FIELD(arg1, void **, 0);
        var_v0 = 0;
        if (var_a1 != temp_a0) {
            if (M2C_FIELD(var_a1, s32 *, 0x20) & 0x1000) {
loop_7:
                var_t4 += M2C_FIELD(var_a1, s32 *, 0x2C);
                var_v0 = 1;
                if (var_t4 < arg2) {
                    var_a1 = M2C_FIELD(var_a1, void **, 0);
                    if (var_a1 != temp_a0) {
                        if (!(M2C_FIELD(var_a1, s32 *, 0x20) & 0x1000)) {
                            goto block_10;
                        }
                        goto loop_7;
                    }
block_10:
                    var_v0 = 0;
                }
            }
        }
    }
    return var_v0;
}
