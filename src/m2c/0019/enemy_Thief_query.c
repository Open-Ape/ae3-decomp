#include "m2c_ee_packed.h"
#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"

extern s128 D_006D17B0;
extern s128 D_006D17C0;
extern s128 D_006D17D0;

/* Gives out the parts enemy, item_chatcher (picks up items) and finishblow (the debris) of the thief robot; 0 for
 * every other name. */
s32 enemy_Thief_query(s32 arg0, s128 arg1) {
    s32 var_v0;

    var_v0 = arg0 + 8;
    if (!sameName(arg1, D_006D17B0)) {
        var_v0 = arg0 + 0x14;
        if (!sameName(arg1, D_006D17C0)) {
            var_v0 = (nameDifference(arg1, D_006D17D0) == 0) ? (arg0 + 0x1C) : 0;
        }
    }
    return var_v0;
}
