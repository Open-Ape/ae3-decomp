#include "common.h"
#include "m2c_macros.h"

/* Returns the end pointer for a substring, shortening the requested range if it would extend past the string. */
void *string_M_fold(void **arg0, s32 arg1, u32 arg2) {
    u32 temp_t7;
    void *temp_v0;

    temp_v0 = *arg0;
    temp_t7 = M2C_FIELD(temp_v0, s32 *, -0xC) - arg1;
    return temp_v0 + arg1 + ((arg2 >= temp_t7) ? temp_t7 : arg2);
}
