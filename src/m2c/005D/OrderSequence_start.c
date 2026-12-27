#include "common.h"
#include "m2c_macros.h"

/* Puts the sequence back to its first order, starts that order and sets the number of finished rounds to 0. */
void OrderSequence_start(void *arg0) {
    void (***temp_a0)(void *);
    void *var_s0;

    var_s0 = arg0;
    temp_a0 = M2C_FIELD(arg0, void (****)(void *), 0x48);
    M2C_FIELD(var_s0, s32 *, 0xC8) = (s32) (var_s0 + 0x48);
    (**temp_a0)(temp_a0);
    M2C_FIELD(var_s0, s32 *, 0xCC) = 0;
    return;
}
