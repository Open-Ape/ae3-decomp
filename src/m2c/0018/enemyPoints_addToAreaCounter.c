#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern M2C_UNK D_0063DD10;

/* Adjusts the separate counter associated with a cached triangle list if the list is found. */
void enemyPoints_addToAreaCounter(s32 arg0, s32 arg1) {
    s32 var_t4;
    void *temp_t6;

    var_t4 = 0;
loop_1:
    temp_t6 = (u8 *)&D_0063DD10 + (var_t4 * 0xC);
    var_t4 += 1;
    if (M2C_FIELD(temp_t6, s32 *, 0x1024) != arg0) {
        goto block_3;
    }
    M2C_FIELD(temp_t6, s32 *, 0x102C) = (s32) (M2C_FIELD(temp_t6, s32 *, 0x102C) + arg1);
    return;
block_3:
    if (var_t4 < 0x40) {
        goto loop_1;
    }
    return;
}
