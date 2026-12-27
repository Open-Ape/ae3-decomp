#include "common.h"
#include "m2c_macros.h"

void *malloc(M2C_UNK);
void *malloc_alloc_oom_malloc(M2C_UNK);

/* Gets the memory of the end node for the map from names to addresses (rows of exdb files, layouts of the guide). */
void tree_construct_NamedData(void **arg0) {
    void *var_v0;

    *arg0 = NULL;
    var_v0 = malloc(0x18);
    if (var_v0 == NULL) {
        var_v0 = malloc_alloc_oom_malloc(0x18);
    }
    *arg0 = var_v0;
}
