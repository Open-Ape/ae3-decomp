#include "common.h"
#include "m2c_macros.h"

void *malloc(M2C_UNK);
void *malloc_alloc_oom_malloc(M2C_UNK);

/* Allocates a node of the font map and copies the file name and the pointer to the font into it. */
void *FontMap_createNode(s32 arg0, void *arg1) {
    void *temp_t7;
    void *temp_v0;
    void *var_s0;

    temp_v0 = malloc(0x18);
    var_s0 = temp_v0;
    if (temp_v0 == NULL) {
        var_s0 = malloc_alloc_oom_malloc(0x18);
    }
    temp_t7 = var_s0 + 0x10;
    if (temp_t7 != NULL) {
        FontMapEntry_copy(temp_t7, arg1);
    }
    return var_s0;
}
