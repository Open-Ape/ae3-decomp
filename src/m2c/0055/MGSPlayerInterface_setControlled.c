#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Takes the controls away from the player, for demos and talks, or gives them back. */
void MGSPlayerInterface_setControlled(void *arg0, s32 arg1) {
    void *temp_t5;
    void *temp_t7;

    if (arg1 & 0xFF) {
        goto block_2;
    }
    temp_t5 = M2C_FIELD(arg0, void **, 4);
    goto block_4;
block_2:
    temp_t7 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(temp_t7, s32 *, 0x6F4) = (s32) (M2C_FIELD(temp_t7, s32 *, 0x6F4) | 0x02000000);
    return;
block_4:
    M2C_FIELD(temp_t5, s32 *, 0x6F4) = (s32) (M2C_FIELD(temp_t5, s32 *, 0x6F4) & 0xFDFFFFFF);
    return;
}
