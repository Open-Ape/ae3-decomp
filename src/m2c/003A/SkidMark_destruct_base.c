#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
void vector_destruct_RibbonPointFlag();
M2C_UNK vector_destruct_RibbonSample();
M2C_UNK std_destroyPointers_RibbonSample();

/* Frees the skid mark with its points; copy for derived classes, which nothing calls. */
void SkidMark_destruct_base(void **arg0) {
    s32 var_s1;
    void *var_s0;

    var_s0 = *arg0;
    var_s1 = var_s0 + 0xC;
    if (var_s0 == NULL) {
        goto block_3;
    }
    vector_destruct_RibbonPointFlag(var_s0 + 0x18);
    std_destroyPointers_RibbonSample(M2C_FIELD(var_s0, s32 *, 0xC), M2C_FIELD(var_s0, s32 *, 0x10), 0);
    vector_destruct_RibbonSample(var_s1);
    operator_delete(var_s0);
    return;
block_3:
    return;
}
