#include "common.h"
#include "m2c_macros.h"

void *malloc(M2C_UNK);
void *malloc_alloc_oom_malloc(M2C_UNK);

/* Gets the memory of the end node for the map from column name to column record in the reader for exdb files. */
void tree_construct_ExdbColumn(void **arg0) {
    void *var_v0;

    *arg0 = NULL;
    var_v0 = malloc(0x18);
    if (var_v0 == NULL) {
        var_v0 = malloc_alloc_oom_malloc(0x18);
    }
    *arg0 = var_v0;
}
