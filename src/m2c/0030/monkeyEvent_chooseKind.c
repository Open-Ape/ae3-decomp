#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Says which group of attacks a monkey may use now: 4 if it was threatened, 1 if mad, 2 or 3 for its gadget, 0
 * otherwise. */
s32 monkeyEvent_chooseKind(u8 arg0, s32 *arg1, f32 fparg0) {
    s32 var_v0;

    var_v0 = 4;
    if (!(arg0 & 0xFF)) {
        var_v0 = 1;
        if (!(fparg0 > 0.0f)) {
            var_v0 = 0;
            if (arg1 != NULL) {
#ifdef VERSION_SCPS_15096
                var_v0 = 2; if (*arg1 != 1) var_v0 = 3;
#else
                var_v0 = 2; if (*arg1 != 2) var_v0 = 3;
#endif
            }
        }
    }
    return var_v0;
}
