#include "common.h"
#include "m2c_macros.h"

M2C_UNK ExdbApeFistCharParam_readRows();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s128 *exdb_getDefaultAllocator();
M2C_UNK exdb_open();
M2C_UNK exdb_close();
s32 exdb_getRowCount();
void NameMap_construct(void *);
s128 *operator_new();
extern M2C_UNK D_006D6C68;

/* Copy of the constructor for derived classes, with the default allocator; reads the table of fighters of the minigame
 * Ape Fist from a file in memory; nobody calls it. */
void ExdbApeFistCharParam_construct_base(s128 **arg0, s32 arg1, s32 arg2) {
    s128 **var_s2;
    s128 *node;
    s128 *var_s0;
    s128 *var_s1;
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
    M2C_FIELD(node, s128 **, 0x14) = var_s1;
    M2C_FIELD(node, s128 ***, 0) = var_s2;
    *var_s2 = node;
    M2C_FIELD(node, s32 *, 8) = exdb_getRowCount();
    var_s0 = *var_s2;
    temp_a0 = M2C_FIELD(var_s0, s32 (****)(M2C_UNK, s32, M2C_UNK *), 0x14);
    M2C_FIELD(var_s0, s32 *, 4) = (**temp_a0)(temp_a0, M2C_FIELD(var_s0, s32 *, 8) * 0xB0, &D_006D6C68);
    ExdbApeFistCharParam_readRows(*var_s2, var_s3);
    ExdbApeFistCharParam_addRowNames((s32 *) *var_s2);
    exdb_close(var_s3);
    return;
block_3:
    return;
}
