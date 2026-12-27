#include "common.h"
#include "m2c_macros.h"

/* Takes a rope or hanger out of the list, also as the current target; called when it is deleted. */
void PlayerGrip_removeTarget(void *arg0, s32 arg1) {
    s32 i;
    s32 *p;

    i = 0;
    do {
        p = M2C_FIELD(arg0, s32 **, 4);
        if (p[i + 0x14] == arg1) {
            if (p[0x24] == arg1) {
                p[0x24] = 0;
            }
            p[i + 0x14] = 0;
            return;
        }
        i++;
    } while (i < 0x10);
}
