#include "m2c_ee_packed.h"
#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"

extern s128 D_0071C3C0; /* "Trigger" */
extern s128 D_0071C3D0; /* "iPosture" */
extern s128 D_0071C3E0; /* "iVectorMap" */
extern s128 D_0071C3F0; /* "MessagePipe" */
extern s128 D_0071C400; /* "iTrapRender" */

s32 RopeEntity_query(s32 arg0, s128 arg1) {
    s32 var_v0;

    var_v0 = arg0 + 0x284;
    if (!sameName(arg1, D_0071C3C0)) {
        var_v0 = arg0 + 0x2F0;
        if (!sameName(arg1, D_0071C3D0)) {
            var_v0 = arg0 + 0x3E0;
            if (!sameName(arg1, D_0071C3E0)) {
                var_v0 = arg0 + 0x4B0;
                if (!sameName(arg1, D_0071C3F0)) {
                    var_v0 = (nameDifference(arg1, D_0071C400) == 0) ? (arg0 + 0x4BC) : 0;
                }
            }
        }
    }
    return var_v0;
}
