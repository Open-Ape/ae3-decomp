#include "common.h"
#include "m2c_macros.h"

M2C_UNK stageCommand_beginGetyou();

/* Signals the start of the catch scene once so the stage can restrict updates during the sequence. */
void CatchAction_beginGetyou(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x150) == 0) {
        stageCommand_beginGetyou();
        M2C_FIELD(arg0, u8 *, 0x150) = 1U;
    }
}
