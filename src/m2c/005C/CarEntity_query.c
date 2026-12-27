#include "m2c_ee_packed.h"
#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"

extern s128 D_007170B0; /* "Trigger" */
extern s128 D_007170C0; /* "Car" */
extern s128 D_007170D0; /* "InfTransmitter" */

s32 CarEntity_query(s32 arg0, s128 arg1) {
    s32 var_v0;

    var_v0 = arg0 + 0x5C;
    if (!sameName(arg1, D_007170B0)) {
        var_v0 = arg0 + 0x58;
        if (!sameName(arg1, D_007170C0)) {
            var_v0 = (nameDifference(arg1, D_007170D0) == 0) ? (arg0 + 0x3B0) : 0;
        }
    }
    return var_v0;
}
