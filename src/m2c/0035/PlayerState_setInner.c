#include "common.h"

void PlayerState_deleteInner();

void PlayerState_setInner(s32 *arg0, s32 arg1) {
    PlayerState_deleteInner(arg0);
    arg0[9] = arg1;
}
