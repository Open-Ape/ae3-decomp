#include "common.h"
#include "m2c_macros.h"

M2C_UNK *malloc_alloc_allocate();

/* Makes the empty map from event names to lists of waiting flags. */
void tree_construct_EventFlagList(void *arg0) {
    M2C_UNK *temp_t7;
    M2C_UNK *temp_t7_2;
    M2C_UNK *temp_v0;
    void *var_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = NULL;
    var_s0 = arg0;
    temp_v0 = malloc_alloc_allocate(0x18);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = temp_v0;
    M2C_FIELD(var_s0, s32 *, 4) = 0;
    M2C_FIELD(temp_v0, s32 *, 0) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 4) = NULL;
    temp_t7 = M2C_FIELD(var_s0, M2C_UNK **, 0);
    M2C_FIELD(temp_t7, M2C_UNK **, 8) = temp_t7;
    temp_t7_2 = M2C_FIELD(var_s0, M2C_UNK **, 0);
    M2C_FIELD(temp_t7_2, M2C_UNK **, 0xC) = temp_t7_2;
    return;
}
