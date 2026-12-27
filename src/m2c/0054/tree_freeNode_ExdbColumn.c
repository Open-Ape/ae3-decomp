#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Frees the memory of one node of the map from column name to column record in the reader for exdb files. */
void tree_freeNode_ExdbColumn(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        free(arg0);
    }
}
