#include "common.h"
#include "m2c_macros.h"

M2C_UNK std_throw_bad_cast();
s32 *vector_index_LocaleFacet(s32, u32);
u32 vector_size_LocaleFacet(s32);
extern u32 D_0072D618;

/* Returns the locale's international currency formatting facet, throwing bad_cast if unavailable. */
s32 std_use_facet_moneypunct_char_international(void **arg0) {
    s32 temp_s0;
    s32 temp_s0_2;
    u32 temp_s1;

    temp_s1 = D_0072D618;
    temp_s0_2 = M2C_FIELD(*arg0, s32 *, 4);
    temp_s0 = *vector_index_LocaleFacet(temp_s0_2, temp_s1);
    if ((temp_s0 == 0) || (temp_s1 >= vector_size_LocaleFacet(temp_s0_2))) {
        std_throw_bad_cast();
    }
    return temp_s0;
}
