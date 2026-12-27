#include "common.h"
#include "m2c_macros.h"

M2C_UNK memset();
extern s32 (*D_0072C610)(void *, s32, s32, s32);
extern M2C_UNK (*D_00746E40)();

/* Clears the work area of a stream and stores its flags; first step before a stream is opened. */
void Sg2ExSt_clearWork(void *arg0, s32 arg1) {
    s32 var_s1;
    void *var_s0;

    var_s1 = arg1;
    var_s0 = arg0;
    memset(var_s0, 0, 0x2E0);
    M2C_FIELD(var_s0, s32 *, 8) = var_s1;
    M2C_FIELD(var_s0, s32 *, 0xC) = var_s1;
    M2C_FIELD(var_s0, s32 *, 0) = 0;
}
