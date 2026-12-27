#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2ExSt_queueCommand();
extern s32 (*D_0072C610)(void *, s32, s32, s32);
extern M2C_UNK (*D_00746E40)();

/* Requests the first data of an opened stream, so that it can start without delay. */
s32 Sg2ExSt_startPreload(void *arg0) {
    s32 var_v0;
    void *var_s0;

    var_v0 = -1;
    var_s0 = arg0;
    if (M2C_FIELD(arg0, s32 *, 0) == 1) {
        M2C_FIELD(arg0, s32 *, 0) = 2;
        if (!(M2C_FIELD(arg0, s32 *, 8) & 1)) {
            Sg2ExSt_queueCommand(var_s0, 2, 0, 0);
        }
        Sg2ExSt_queueCommand(var_s0, 1, M2C_FIELD(var_s0, s32 *, 0x230), M2C_FIELD(var_s0, s32 *, 0x234));
        if (M2C_FIELD(var_s0, s32 *, 8) & 0x10) {
            Sg2ExSt_queueCommand(var_s0, 0x10, 0, 0);
        }
        var_v0 = 0;
    }
    return var_v0;
}
