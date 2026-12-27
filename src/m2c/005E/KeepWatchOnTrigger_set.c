#include "common.h"
#include "m2c_macros.h"

M2C_UNK ScrollConsole_print();
s32 scrollConsoles_find();
s32 SHandle_h2p();
extern M2C_UNK D_00719180;
extern M2C_UNK D_00719188;

/* Stores the value and, when it differs from the last one, prints the names of the watched object and of the owner to
 * the debug console 'trap'. */
void KeepWatchOnTrigger_set(void *arg0, s32 arg1) {
    s32 var_s0;
    s32 var_s1;
    u8 var_s3;
    void *var_s2;

    var_s3 = arg1 & 0xFF;
    var_s2 = arg0;
    if (M2C_FIELD(arg0, u8 *, 0x14) != var_s3) {
        var_s0 = M2C_FIELD(arg0, s32 *, 0x18);
        var_s1 = var_s0 + 0x80;
        var_s0 += 0x60;
        ScrollConsole_print(SHandle_h2p(scrollConsoles_find(&D_00719180)), &D_00719188, var_s1, var_s0);
    }
    M2C_FIELD(var_s2, u8 *, 0x14) = var_s3;
}
