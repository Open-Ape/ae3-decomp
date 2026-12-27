#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_preDraw(s32);

/* Puts the models of all actors to their places before the picture is drawn; runs once in every frame. */
void castKeeper_preDraw(s32 arg0) {
    s32 *var_s0;
    s32 temp_t7;
    s32 var_s1;

    var_s0 = (s32 *)(arg0 + 0xC);
    var_s1 = 4;
    do {
        temp_t7 = *var_s0;
        var_s0 += 4;
        if (temp_t7 != 0) {
            Puppet_preDraw(temp_t7);
        }
        var_s1 -= 1;
    } while (var_s1 >= 0);
}
