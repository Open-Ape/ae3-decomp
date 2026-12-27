#include "common.h"
#include "m2c_macros.h"

s32 *malloc(s32);
s32 *malloc_alloc_oom_malloc(s32);

/* Allocates space for the requested number of texture IDs and leaves the vector empty until the caller copies them. */
void vector_construct_base_DrawListTexture(void *arg0, s32 arg1, const void *alloc) {
    s32 *var_v0;
    s32 var_s1;
    s32 var_s2;
    void *var_s0;

    M2C_FIELD(arg0, s32 **, 0) = NULL;
    var_s0 = arg0;
    M2C_FIELD(arg0, s32 **, 4) = NULL;
    var_s1 = arg1;
    M2C_FIELD(var_s0, void **, 8) = NULL;
    if (arg1 != 0) {
        var_s2 = arg1 * 4;
        var_v0 = malloc(var_s2);
        if (var_v0 == NULL) {
            var_v0 = malloc_alloc_oom_malloc(var_s2);
        }
    } else {
        var_v0 = NULL;
    }
    M2C_FIELD(var_s0, s32 **, 0) = var_v0;
    M2C_FIELD(var_s0, s32 **, 4) = var_v0;
    M2C_FIELD(var_s0, void **, 8) = (void *) ((s32 *)var_v0 + var_s1);
}
