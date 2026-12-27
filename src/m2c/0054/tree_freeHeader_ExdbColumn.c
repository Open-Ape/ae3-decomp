#include "common.h"
#include "m2c_macros.h"

M2C_UNK free(M2C_UNK *);

/* Frees the end node when the map is destroyed; for the map from column name to column record in the reader for exdb
 * files. */
void tree_freeHeader_ExdbColumn(M2C_UNK **arg0) {
    free(*arg0);
}
