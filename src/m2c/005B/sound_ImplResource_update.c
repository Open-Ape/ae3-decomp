#include "common.h"
#include "m2c_macros.h"

s32 vab_open(s32);
M2C_UNK vab_setSpuAddress(s32, s32);
M2C_UNK SoundHdLoader_update(void *);

/* Moves the loading in the background on and makes the set known to the sound library once its header file is there. */
void sound_ImplResource_update(void *arg0) {
    s32 temp_t7_2;
    s32 temp_v0;
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0x50);
    if (temp_t7 != NULL) {
        SoundHdLoader_update(temp_t7);
        if (M2C_FIELD(arg0, s32 *, 0x54) == 0) {
            temp_t7_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x50), s32 *, 0x14);
            if (temp_t7_2 != 0) {
                temp_v0 = vab_open(temp_t7_2);
                M2C_FIELD(arg0, s32 *, 4) = temp_v0;
                vab_setSpuAddress(temp_v0, M2C_FIELD(arg0, s32 *, 0x14));
                M2C_FIELD(arg0, s32 *, 0x54) = 1;
            }
        }
    }
}
