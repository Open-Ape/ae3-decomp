#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern M2C_UNK monkey_StickerProcess_vtable;
extern M2C_UNK D_00707470;
extern M2C_UNK D_007074A8;
extern M2C_UNK D_007074F0;
extern M2C_UNK D_00707528;

/* Prepares a monkey that is fixed to an object; notes a message if its settings are missing or too short, and then the
 * monkey does nothing. */
void monkey_StickerProcess_construct(void *arg0, s32 arg1, void *arg2, void *arg3) {
    M2C_UNK *var_t7;

    M2C_FIELD(arg0, s32 *, 4) = arg1;
    M2C_FIELD(arg0, M2C_UNK **, 8) = NULL;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_StickerProcess_vtable;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, void **, 0x14) = arg2;
    M2C_FIELD(arg0, void **, 0x18) = arg3;
    if (arg2 != NULL) {
        goto block_3;
    }
    var_t7 = &D_00707470;
block_2:
    M2C_FIELD(arg0, M2C_UNK **, 8) = var_t7;
    return;
block_3:
    if (M2C_FIELD(arg2, s32 *, 0x44) != 0) {
        goto block_5;
    }
    var_t7 = &D_007074A8;
    goto block_2;
block_5:
    if (arg3 == NULL) {
        goto block_7;
    }
    goto block_9;
block_7:
    var_t7 = &D_007074F0;
    goto block_2;
block_9:
    if (M2C_FIELD(arg3, s32 *, 0x44) >= 4) {
        goto block_11;
    }
    M2C_FIELD(arg0, M2C_UNK **, 8) = &D_00707528;
block_11:
    return;
}
