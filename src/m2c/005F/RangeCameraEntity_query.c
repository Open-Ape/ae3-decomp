#include "m2c_ee_packed.h"
#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"

extern s128 D_0071AF30; /* "Trigger" */
extern s128 D_0071AF40; /* "MessagePipe" */
extern s128 D_0071AF50; /* "QueryComment" */

s32 RangeCameraEntity_query(s32 arg0, s128 arg1) {
    s32 var_v0;

    var_v0 = arg0 + 0xF74;
    if (!sameName(arg1, D_0071AF30)) {
        var_v0 = arg0 + 0x10D4;
        if (!sameName(arg1, D_0071AF40)) {
            var_v0 = (nameDifference(arg1, D_0071AF50) == 0) ? (arg0 + 0x10E0) : 0;
        }
    }
    return var_v0;
}
