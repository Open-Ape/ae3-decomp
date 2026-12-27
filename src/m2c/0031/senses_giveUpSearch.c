#include "common.h"
#include "m2c_macros.h"

void senses_giveUpSearch(void **arg0) {
    void *temp_t7;

    temp_t7 = *arg0;
    M2C_FIELD(temp_t7, s8 *, 0x31) = 0;
    M2C_FIELD(temp_t7, f32 *, 0x38) = -1.0f;
    M2C_FIELD(temp_t7, s32 *, 0x34) = (s32) (M2C_FIELD(temp_t7, s32 *, 0x34) + 1);
}
