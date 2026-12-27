#include "common.h"
#include "m2c_macros.h"

void CTask_kill(s32);
s32 SHandle_h2p(s32);

/* Removes the texts with play time, dog tags and hostages before the screen closes. */
void mgsSpecialScreen_removeNumbers(void *arg0) {
    CTask_kill(SHandle_h2p(M2C_FIELD(arg0, s32 *, 0x108)));
    CTask_kill(SHandle_h2p(M2C_FIELD(arg0, s32 *, 0x110)));
    CTask_kill(SHandle_h2p(M2C_FIELD(arg0, s32 *, 0x10C)));
}
