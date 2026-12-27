#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(s32);
extern s32 D_00697D40;

/* Frees the distance range of the sound; the copy of the destructor for derived classes, never called. */
void SoundEffect_destruct_base(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x8C);
    if (temp_t7 != 0) {
        operator_delete(temp_t7);
    }
    D_00697D40 -= 1;
}
