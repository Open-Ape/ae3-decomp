#include "common.h"
#include "m2c_macros.h"

M2C_UNK free(M2C_UNK *);

/* Frees the end node when the map is destroyed; for the map from names to addresses (rows of exdb files, layouts of
 * the guide). */
void tree_freeHeader_NamedData(M2C_UNK **arg0) {
    free(*arg0);
}
