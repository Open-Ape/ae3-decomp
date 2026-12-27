#include "common.h"
#include "m2c_macros.h"

s32 senses_getAlarm(s32);
int monkey_CalmProcess_updateStep(void *, void *, void *, s32);

/* Runs the current step of the calm monkey each frame and asks it to stop as soon as the monkey is alarmed. */
int monkey_CalmProcess_update(void *arg0, s32 arg1) {
    return monkey_CalmProcess_updateStep(arg0 + 8, arg0, arg0 + 0x10, ((senses_getAlarm(M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x20)) ^ 1) == 0) ? (arg1 | 2) : arg1);
}
