#include "common.h"
#include "m2c_macros.h"

void **std_use_facet_ctype_char();
s32 std_use_facet_num_put_char();
s32 std_use_facet_num_get_char();
s32 std_has_facet_ctype_char();
s32 std_has_facet_num_put_char();
s32 std_has_facet_num_get_char();

/* Remembers the locale components for characters, writing and reading numbers in the stream when it is initialised, so
 * that they need no search later. */
void std_basic_ios_char_M_cache_facets(void *arg0, M2C_UNK *arg1) {
    if (std_has_facet_ctype_char(arg1) != 0) {
        M2C_FIELD(arg0, void ***, 0xC8) = std_use_facet_ctype_char(arg1);
    } else {
        M2C_FIELD(arg0, void ***, 0xC8) = NULL;
    }
    if (std_has_facet_num_put_char(arg1) != 0) {
        M2C_FIELD(arg0, s32 *, 0xCC) = std_use_facet_num_put_char(arg1);
    } else {
        M2C_FIELD(arg0, s32 *, 0xCC) = 0;
    }
    if (std_has_facet_num_get_char(arg1) != 0) {
        M2C_FIELD(arg0, s32 *, 0xD0) = std_use_facet_num_get_char(arg1);
    } else {
        M2C_FIELD(arg0, s32 *, 0xD0) = 0;
    }
}
