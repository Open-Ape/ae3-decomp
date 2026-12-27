#include "common.h"

s32 player_hasAnyCostume();
extern u8 D_00647930;

/* Turns energy items into a single chip in the demo edition as long as the player owns no costume; other kinds stay as
 * they are. */
s32 breakable_replaceEnergyInDemo(s32 arg0) {
    if (D_00647930 != 0 && player_hasAnyCostume() == 0) {
        if ((u32)(arg0 - 0xA) < 2U) {
            return 0;
        }
    }
    return arg0;
}
