#include "common.h"
#include "m2c_macros.h"

M2C_UNK **operator_new(s32);
void MpegDemoScene_construct(void *, void *, s32, s32);

/* Makes the scene that plays the film with the given name; the flags say that the gallery or the program start follows
 * it. */
M2C_UNK **MpegDemoScene_create(void *arg0, s32 arg1, s32 arg2) {
    M2C_UNK **temp_v0;
    M2C_UNK **var_s2;
    s32 var_s0;
    s32 var_s1;
    void *var_s3;

    var_s3 = arg0;
    var_s0 = arg1 & 0xFF;
    var_s1 = arg2 & 0xFF;
    var_s2 = operator_new(0x140);
    MpegDemoScene_construct(var_s2, var_s3, var_s0, var_s1);
    return var_s2;
}
