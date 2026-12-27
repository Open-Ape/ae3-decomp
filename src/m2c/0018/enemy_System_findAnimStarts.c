#include "common.h"
#include "m2c_macros.h"

M2C_UNK AnimSequences_find();
M2C_UNK snprintf();
s32 enemy_System_findAnimTableIndex();
extern M2C_UNK D_0063DD10;
extern M2C_UNK D_006D09B0;

/* During enemy construction, finds starting clips for the existing sequence labels if the named table exists. */
void enemy_System_findAnimStarts(s32 arg0, s32 arg1) {
    u8 sp[0x40];
    s32 temp_v0;
    void *temp_t7;

    snprintf(sp, 0x40, &D_006D09B0, arg1);
    temp_v0 = enemy_System_findAnimTableIndex(&D_0063DD10, sp);
    temp_t7 = (u8 *)&D_0063DD10 + (temp_v0 * 8);
    if (temp_v0 >= 0) {
        AnimSequences_find(arg0, M2C_FIELD(temp_t7, s32 *, 0x1328), M2C_FIELD(temp_t7, s32 *, 0x132C));
    }
}
