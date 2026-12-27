#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);
M2C_UNK CatchTarget_Monkey_beginParry();

/* Asks the monkey to prepare a possible parry when the catch attempt reaches it. */
void CatchTarget_Monkey_onStrike(void *arg0) {
    CatchTarget_Monkey_beginParry(arg0);
}
