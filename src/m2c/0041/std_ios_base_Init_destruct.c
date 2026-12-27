#include "common.h"
#include "m2c_macros.h"

M2C_UNK std_ios_base_Init_S_ios_destroy();
extern s32 D_0069E614;

/* Destroys the standard streams when the last source file that uses them is finished; called at program end. */
void std_ios_base_Init_destruct(void) {
    s32 temp_t7;

    temp_t7 = D_0069E614 - 1;
    D_0069E614 = temp_t7;
    if (temp_t7 == 0) {
        std_ios_base_Init_S_ios_destroy();
    }
}
