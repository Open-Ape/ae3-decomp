#include "common.h"
#include "m2c_macros.h"

M2C_UNK personalPhone_holdStage();

/* Holds the stage and starts the call when the stage begins the event of the telephone. */
void PersonalPhoneEvent_begin(void *arg0) {
    personalPhone_holdStage();
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x90), s8 *, 5) = 1;
}
