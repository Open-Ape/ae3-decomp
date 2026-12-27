#include "common.h"
#include "m2c_macros.h"

/* Raises the state of a zone to at least the given one: 2 with a point inside, 1 for its neighbors if they are asked
 * for too. */
void SceneZone_raiseState(u8 *arg0, s32 arg1, u8 arg2) {
    s32 i;

    if (M2C_FIELD(arg0, s32 *, 0x74) < arg1) {
        M2C_FIELD(arg0, s32 *, 0x74) = arg1;
    }
    if (arg2) {
        if (arg1 == 2) {
            for (i = 0; i < M2C_FIELD(arg0, s32 *, 0x7C); i++) {
                SceneZone_raiseState(((u8 **)(arg0 + 0x80))[i], 1, 0);
            }
        }
    }
}
