#include "common.h"
#include "m2c_macros.h"

s32 PlayerHangerState_followHanger(void *, _Bool);

/* Step in which the player hangs from the hanger, every frame, and can lean to the sides with the stick. */
s32 PlayerHangerState_hang(void *arg0) {
    return PlayerHangerState_followHanger(arg0, 1);
}
