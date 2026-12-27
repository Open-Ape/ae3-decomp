#include "common.h"
#include "m2c_macros.h"

M2C_UNK string_constructCopy();

/* Copies a name and the pointer to its set of sounds into a new node of the map. */
void pair_copy_SoundResourceSlot(void *arg0, void *arg1) {
    string_constructCopy(arg0, arg1);
    M2C_FIELD(arg0, s32 *, 4) = (s32) M2C_FIELD(arg1, s32 *, 4);
}
