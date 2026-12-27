#include "common.h"
#include "m2c_macros.h"

M2C_UNK stickInputs_finish();
M2C_UNK spriteLayers_delete(M2C_UNK);
M2C_UNK mgsTasks_destroy(s32);

/* Stops reading the sticks and removes the memory card check from the screen. */
s32 MGSMCCheckScene_end(void *arg0) {
    stickInputs_finish();
    mgsTasks_destroy(M2C_FIELD(arg0, s32 *, 8));
    spriteLayers_delete(0x1B);
    return 2;
}
