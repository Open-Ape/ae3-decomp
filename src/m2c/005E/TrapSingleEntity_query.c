#include "m2c_ee_packed.h"
#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"

extern s128 D_007194C0; /* "iDashBallHolder" */
extern s128 D_00719500; /* "iTrapTracker" */
extern s128 D_00719510; /* "iArgBreak" */
extern s128 D_00719520; /* "MessagePipe" */
extern s128 D_00719530; /* "iFogParamHolder" */
extern s128 D_00719540; /* "iLightHolder" */
extern s128 D_00719550; /* "iSpring" */

s32 TrapSingleEntity_query(s32 arg0, s128 arg1) {
    s32 var_v0;

    var_v0 = arg0 + 0x60;
    if (!sameName(arg1, D_00719500)) {
        var_v0 = arg0 + 0x64;
        if (!sameName(arg1, D_00719510)) {
            var_v0 = arg0 + 0x8A4;
            if (!sameName(arg1, D_00719520)) {
                var_v0 = arg0 + 0x68;
                if (!sameName(arg1, D_007194C0)) {
                    var_v0 = arg0 + 0x6C;
                    if (!sameName(arg1, D_00719530)) {
                        var_v0 = arg0 + 0x74;
                        if (!sameName(arg1, D_00719540)) {
                            var_v0 = (nameDifference(arg1, D_00719550) == 0) ? (arg0 + 0x7C) : 0;
                        }
                    }
                }
            }
        }
    }
    return var_v0;
}
