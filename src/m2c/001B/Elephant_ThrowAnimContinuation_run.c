#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_zou_Machine_dispatch(void *, M2C_UNK);
M2C_UNK enemy_ActionMachine_dispatch(s32, M2C_UNK);

/* Is called when the motion of throwing is over; ends the throw and lets the elephant walk to its target. */
void Elephant_ThrowAnimContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    enemy_ActionMachine_dispatch(arg2 + 0x620, 2);
    zak_zou_Machine_dispatch(arg2, 2);
}
