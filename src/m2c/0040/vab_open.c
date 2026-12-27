#include "common.h"
#include "m2c_macros.h"

s32 DIntr();
M2C_UNK EIntr();
extern s32 D_0074F840;

/* Registers a sound bank whose header has been loaded and returns its id, -2 if there is no free slot, -3 if the
 * header is bad. */
s32 vab_open(void *arg0) {
    s32 temp_v0;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    void *var_s0;

    var_s0 = arg0;
    var_s2 = -2;
    var_s3 = DIntr();
    temp_v0 = vab_findFreeSlot();
    var_s1 = temp_v0;
    if (temp_v0 >= 0) {
        var_s2 = -3;
        var_s2 = (~vab_attachHeader((u8 *)&D_0074F840 + (temp_v0 * 0x2C), var_s0) != 0) ? var_s1 : -3;
        if (var_s3 != 0) {
            EIntr();
        }
    }
    return var_s2;
}
