#include "common.h"
#include "m2c_macros.h"

M2C_UNK ExdbApeFistCharParam_readRows();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK exdb_open();
M2C_UNK exdb_close();
s32 exdb_getRowCount();
M2C_UNK NameMap_construct();
s128 *operator_new();
extern M2C_UNK D_006D6C68;

/* Copy for derived classes of the constructor that takes an allocator; reads the table of fighters of the minigame Ape
 * Fist from a file in memory; nobody calls it. */
void ExdbApeFistCharParam_constructWithAllocator_base(s128 **arg0, s32 arg1, s32 arg2, s32 arg3) {
    s128 **var_s1;
    s128 *temp_v0;
    s128 *var_s0;
    s32 (***temp_a0)(M2C_UNK, s32, M2C_UNK *);
    s32 var_s2;
    s32 var_s3;

    *arg0 = NULL;
    var_s1 = arg0;
    var_s2 = arg1;
    var_s3 = arg3;
    if (var_s2 == 0) {
        goto block_3;
    }
    exdb_open(var_s2, arg2);
    temp_v0 = operator_new(0x18);
    var_s0 = temp_v0;
    NameMap_construct((u8 *) temp_v0 + 0x10);
    M2C_FIELD(var_s0, s32 *, 0x14) = var_s3;
    M2C_FIELD(var_s0, s128 ***, 0) = var_s1;
    *var_s1 = var_s0;
    M2C_FIELD(var_s0, s32 *, 8) = exdb_getRowCount();
    var_s0 = *var_s1;
    temp_a0 = M2C_FIELD(var_s0, s32 (****)(M2C_UNK, s32, M2C_UNK *), 0x14);
    M2C_FIELD(var_s0, s32 *, 4) = (**temp_a0)(temp_a0, M2C_FIELD(var_s0, s32 *, 8) * 0xB0, &D_006D6C68);
    ExdbApeFistCharParam_readRows(*var_s1, var_s2);
    ExdbApeFistCharParam_addRowNames((s32 *) *var_s1);
    exdb_close(var_s2);
    return;
block_3:
    return;
}
