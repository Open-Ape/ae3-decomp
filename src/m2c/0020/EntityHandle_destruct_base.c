#include "common.h"
#include "m2c_macros.h"

s32 EntityHandle_isValid();

void EntityHandle_destruct_base(void **arg0) {
    void *temp_t6;

    if (EntityHandle_isValid(arg0) != 0) {
        temp_t6 = *arg0;
        M2C_FIELD(temp_t6, s32 *, 0x54) = (s32) (M2C_FIELD(temp_t6, s32 *, 0x54) - 1);
    }
}
