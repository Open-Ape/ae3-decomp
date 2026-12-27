#include "common.h"
#include "m2c_macros.h"

M2C_UNK free(s32);

/* Frees the header node of a map from names to yes or no values. */
void tree_freeHeader_StringBool(s32 *arg0) {
    free(*arg0);
}
