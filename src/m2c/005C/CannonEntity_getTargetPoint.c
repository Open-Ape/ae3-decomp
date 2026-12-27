#include "common.h"
#include "m2c_macros.h"

s128 getPlayerPosition();
extern M2C_UNK (*ButtonTrigger_vtable)(void *, M2C_UNK);

/* The point at which the cannon aims: the target that belongs to the search area where the player is, otherwise the
 * player himself. */
s128 CannonEntity_getTargetPoint(void *arg0) {
    s128 var_v0;
    u32 temp_t6;

    if (M2C_FIELD(arg0, u8 *, 0x9F4) != 0) {
        temp_t6 = M2C_FIELD(arg0, u32 *, 0x9E0);
        if (temp_t6 != -1U) {
            if (temp_t6 < 6U) {
                var_v0 = M2C_FIELD(((temp_t6 * 0x70) + arg0), s128 *, 0x490);
            } else {
                goto block_5;
            }
        } else {
            goto block_5;
        }
    } else {
block_5:
        var_v0 = getPlayerPosition();
    }
    return var_v0;
}
