#include "common.h"
#include "m2c_macros.h"

void *malloc(M2C_UNK);
void *malloc_alloc_oom_malloc(M2C_UNK);

/* Makes the head node of the map of letter corrections. */
void LetterOffsetMap_construct(void **arg0) {
    void *var_v0;

    *arg0 = NULL;
    var_v0 = malloc(0x24);
    if (var_v0 == NULL) {
        var_v0 = malloc_alloc_oom_malloc(0x24);
    }
    *arg0 = var_v0;
}
