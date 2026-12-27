#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern M2C_UNK **D_00693C84;
extern s32 D_00693C8C;

/* Takes a destroyed security camera out of the list of the area's cameras. */
void MGSMonicaEntity_removeCamera(s32 arg0, void *arg1) {
    M2C_UNK **temp_t7;
    M2C_UNK **var_t6;

    D_00693C8C -= 1;
    if (D_00693C84 != arg1) {
        goto block_2;
    }
    D_00693C84 = M2C_FIELD(arg1, M2C_UNK ***, 0xE0);
    return;
block_2:
    var_t6 = D_00693C84;
loop_3:
    temp_t7 = M2C_FIELD(var_t6, M2C_UNK ***, 0xE0);
    if (temp_t7 != NULL) {
        goto block_5;
    }
    goto block_11;
block_5:
    if (temp_t7 != arg1) {
        goto block_8;
    }
    goto block_10;
block_8:
    var_t6 = temp_t7;
    goto loop_3;
block_10:
    M2C_FIELD(var_t6, M2C_UNK ***, 0xE0) = (M2C_UNK **) M2C_FIELD(temp_t7, M2C_UNK ***, 0xE0);
    return;
block_11:
    D_00693C8C += 1;
    return;
}
