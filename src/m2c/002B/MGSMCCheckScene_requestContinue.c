#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK **D_006939C8;

/* Tells the scene that the memory card check is done and the mini game may go on. */
void MGSMCCheckScene_requestContinue(void) {
    if (D_006939C8 != NULL) {
        M2C_FIELD(D_006939C8, s32 *, 0x10) = 1;
    }
}
