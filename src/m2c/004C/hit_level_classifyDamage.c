#include "common.h"
#include "m2c_macros.h"

/* Sorts a hit by its strength: below 5 is light (0), below 14 medium (1), anything else heavy (2). */
s32 hit_level_classifyDamage(f32 fparg0) {
    s32 var_v0;

    var_v0 = 0;
    if (!(fparg0 < 5.0f)) {
        var_v0 = 1;
        if (!(fparg0 < 14.0f)) {
            var_v0 = 2;
        }
    }
    return var_v0;
}
