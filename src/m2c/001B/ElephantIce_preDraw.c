#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_preDraw(s32);

/* Prepares both models of the ice for drawing in every frame, as far as they exist. */
void ElephantIce_preDraw(void *arg0) {
    s32 temp_t7;
    s32 temp_t7_2;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0);
    if (temp_t7 != 0) {
        Puppet_preDraw(temp_t7);
    }
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_t7_2 != 0) {
        Puppet_preDraw(temp_t7_2);
    }
}
