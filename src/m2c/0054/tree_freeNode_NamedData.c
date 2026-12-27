#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Frees the memory of one node of the map from names to addresses (rows of exdb files, layouts of the guide). */
void tree_freeNode_NamedData(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        free(arg0);
    }
}
