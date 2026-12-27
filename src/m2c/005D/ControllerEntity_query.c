#include "m2c_ee_packed.h"
#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"

extern s128 D_007175C0; /* "Trigger" */
extern s128 D_007175D0; /* "MessagePipe" */
extern s128 D_007175E0; /* "ValueIfc" */

s32 ControllerEntity_query(s32 arg0, s128 arg1) {
    s32 var_v0;

    var_v0 = arg0 + 0x58;
    if (!sameName(arg1, D_007175C0)) {
        var_v0 = arg0 + 0xF4;
        if (!sameName(arg1, D_007175D0)) {
            var_v0 = (nameDifference(arg1, D_007175E0) == 0) ? (arg0 + 0x100) : 0;
        }
    }
    return var_v0;
}
