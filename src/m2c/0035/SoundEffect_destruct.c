#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK **);
extern s32 D_00697D40;

/* Frees the distance range of a finished sound and lowers the count of sound effects. */
void SoundEffect_destruct(void *arg0) {
    M2C_UNK **temp_t7;

    temp_t7 = M2C_FIELD(arg0, M2C_UNK ***, 0x8C);
    if (temp_t7 != NULL) {
        operator_delete(temp_t7);
    }
    D_00697D40 -= 1;
}
