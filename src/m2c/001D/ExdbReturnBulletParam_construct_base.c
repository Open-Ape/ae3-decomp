#include "common.h"
#include "m2c_macros.h"

M2C_UNK ExdbReturnBulletParam_readRows();
M2C_UNK **exdb_getDefaultAllocator();
M2C_UNK exdb_open();
M2C_UNK exdb_close();
s32 exdb_getRowCount();
void NameMap_construct(void *);
M2C_UNK **operator_new();
extern M2C_UNK D_006DAC30;

/* Makes the table of bullets that can be sent back from the data of its file, with memory from the general allocator
 * for tables; copy for derived classes, not called. */
void ExdbReturnBulletParam_construct_base(M2C_UNK **arg0, s32 arg1, s32 arg2) {
    M2C_UNK **node;
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;
    M2C_UNK **var_s2;
    s32 (***temp_a0)(M2C_UNK, s32, M2C_UNK *);
    s32 var_s3;

    *arg0 = NULL;
    var_s2 = arg0;
    var_s3 = arg1;
    if (var_s3 == 0) {
        goto block_3;
    }
    exdb_open(var_s3, arg2);
    node = operator_new(0x18);
    var_s1 = exdb_getDefaultAllocator();
    NameMap_construct((u8 *)node + 0x10);
    M2C_FIELD(node, M2C_UNK ***, 0x14) = var_s1;
    M2C_FIELD(node, M2C_UNK ***, 0) = var_s2;
    *var_s2 = node;
    M2C_FIELD(node, s32 *, 8) = exdb_getRowCount();
    var_s0 = *var_s2;
    temp_a0 = M2C_FIELD(var_s0, s32 (****)(M2C_UNK, s32, M2C_UNK *), 0x14);
    M2C_FIELD(var_s0, s32 *, 4) = (**temp_a0)(temp_a0, M2C_FIELD(var_s0, s32 *, 8) * 0x240, &D_006DAC30);
    ExdbReturnBulletParam_readRows(*var_s2, var_s3);
    ExdbReturnBulletParam_addRowNames(*var_s2);
    exdb_close(var_s3);
    return;
block_3:
    return;
}
