#include "common.h"
#include "m2c_macros.h"

M2C_UNK MemoryManager_free();
M2C_UNK operator_delete();

/* Frees both streams; the copy of the destructor for derived classes, never called. */
void SoundStream_destruct_base(M2C_UNK **arg0) {
    M2C_UNK *var_s0;
    s32 var_s1;
    M2C_UNK **ep;

    var_s1 = 0;
loop_1:
    ep = arg0 + var_s1;
#ifdef VERSION_SCPS_15096
    var_s0 = ep[9];
#else
    var_s0 = ep[25];
#endif
    var_s1 += 1;
    if (var_s0 == NULL) {
        goto block_3;
    }
    MemoryManager_free(M2C_FIELD(var_s0, M2C_UNK **, 0xC));
    operator_delete(var_s0);
block_3:
    if (var_s1 < 2) {
        goto loop_1;
    }
    return;
}
