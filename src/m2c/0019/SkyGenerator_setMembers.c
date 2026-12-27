#include "common.h"
#include "m2c_macros.h"

s32 enemy_System_countPlaces();
M2C_UNK enemy_System_collectPlaces();
s32 operator_newArray();

/* Makes the list of all places of the stage with the given tag, sorted by their number; called once while the stage
 * sets its options. */
void SkyGenerator_setMembers(void *arg0, s32 arg1) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_t7;

    temp_v0 = enemy_System_countPlaces(arg1);
    M2C_FIELD(arg0, s32 *, 0x874) = temp_v0;
    temp_v0_2 = operator_newArray(temp_v0 * 4);
    M2C_FIELD(arg0, s32 *, 0x870) = temp_v0_2;
    M2C_FIELD(arg0, s32 *, 0x86C) = temp_v0_2;
    enemy_System_collectPlaces(arg1, temp_v0_2, 1);
    var_t7 = M2C_FIELD(arg0, s32 *, 0x874);
    if (var_t7 > 0) {
        do {
            var_t7 -= 1;
        } while (var_t7 != 0);
    }
}
