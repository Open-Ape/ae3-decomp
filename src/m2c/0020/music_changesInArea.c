#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"

s32 player_wearsCostume(void);
void *area_getMusicName(void *, s32);
extern void *D_006477E8;

/* Whether another area has different music from the present one; 0 while the player wears a costume. */
s32 music_changesInArea(s32 arg0) {
    s128 sp[2];
    s32 var_s1;
    s32 var_v0;
    void *temp_s0;

    var_s1 = 0;
    if (player_wearsCostume() == 0) {
        temp_s0 = D_006477E8;
        area_getMusicName(sp, arg0);
        var_v0 = 0;
        if (sameName(M2C_FIELD(temp_s0, s128 *, 0x10), sp[0])) {
            var_v0 = sameName(M2C_FIELD(temp_s0, s128 *, 0x20), sp[1]) != 0;
        }
        var_s1 = var_v0 ^ 1;
    }
    return var_s1;
}
