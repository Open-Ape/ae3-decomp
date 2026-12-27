#include "common.h"
#include "m2c_macros.h"

M2C_UNK *operator_new();
M2C_UNK *malloc_alloc_oom_malloc();
M2C_UNK *malloc(M2C_UNK);

/* Copy of the constructor for derived classes: makes an empty list of small effects. */
void EntityOwnedEffectList_construct_base(M2C_UNK **arg0) {
    u8 scratch[32];
    M2C_UNK **var_s1;
    M2C_UNK *var_s0;
    M2C_UNK *var_v0;

    var_s1 = arg0;
    var_s0 = operator_new(0x10);
    var_v0 = malloc(0xC);
    if (var_v0 != NULL) {
        goto block_2;
    }
    var_v0 = malloc_alloc_oom_malloc(0xC);
block_2:
    *var_s0 = var_v0;
    var_s0[1] = 0;
    var_s0[2] = 0;
    var_s0[3] = 0;
    *var_s1 = var_s0;
    M2C_FIELD(var_v0, M2C_UNK **, 0) = var_v0;
    M2C_FIELD(var_v0, M2C_UNK **, 4) = var_v0;
    return;
}
