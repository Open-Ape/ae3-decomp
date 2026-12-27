#include "common.h"
#include "m2c_macros.h"

/* Called when an event of a motion begins; the test object only counts through its properties, probably a leftover of
 * a debug output. */
void DebugEventReceiver_onBegin(s32 arg0, void *arg1) {
    s32 var_t7;

    var_t7 = M2C_FIELD(arg1, s32 *, 0x18);
    if (var_t7 > 0) {
        do {
            var_t7 -= 1;
        } while (var_t7 != 0);
    }
}
