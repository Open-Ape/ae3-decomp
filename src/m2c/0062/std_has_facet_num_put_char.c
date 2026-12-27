#include "common.h"
#include "m2c_macros.h"

s32 *vector_index_LocaleFacet(s32, u32);
u32 vector_size_LocaleFacet(s32);
extern u32 D_0072D5D0;

/* Tells whether a locale has the component that writes numbers. */
s32 std_has_facet_num_put_char(void **arg0) {
    s32 temp_s1;
    s32 var_s2;
    u32 temp_s0;

    var_s2 = 0;
    temp_s0 = D_0072D5D0;
    temp_s1 = M2C_FIELD(*arg0, s32 *, 4);
    if (temp_s0 < vector_size_LocaleFacet(temp_s1)) {
        var_s2 = *vector_index_LocaleFacet(temp_s1, temp_s0) != 0;
    }
    return var_s2;
}
