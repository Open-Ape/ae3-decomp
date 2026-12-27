#include "common.h"
#include "m2c_macros.h"
void **AimTarget_getEntity(void *);
void AimList_remove(void *, s32);

/* After updating the targets, removes invalid or dying entries and lets the derived list update its shot handles. */
void LockList_onUpdate(void **arg0) {
    s32 var_s0;
    void **var_s1;

    var_s0 = 0;
    if (M2C_FIELD(arg0, s32 *, 8) > 0) {
        var_s1 = arg0;
        do {
            void *entry = M2C_FIELD(var_s1, void ***, 4)[var_s0];
            if (AimTarget_getEntity(entry) == 0) {
                AimList_remove(var_s1, var_s0);
            } else {
                var_s0 += 1;
            }
        } while (var_s0 < M2C_FIELD(var_s1, s32 *, 8));
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void **), 0x1C)(arg0);
}
