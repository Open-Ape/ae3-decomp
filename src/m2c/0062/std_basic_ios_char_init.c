#include "common.h"
#include "m2c_macros.h"

M2C_UNK std_ios_base_M_init(s32);
M2C_UNK std_basic_ios_char_M_cache_facets(void *, s32);
extern s32 D_00728A58;
extern s32 D_00728A64;

/* Initializes the stream's formatting and locale, attaches its buffer and sets the initial error state according to
 * whether a buffer exists. */
void std_basic_ios_char_init(void *arg0, s32 arg1) {
    s32 var_t7;

    std_ios_base_M_init(arg0 + 8);
    std_basic_ios_char_M_cache_facets(arg0, arg0 + 0xB0);
    M2C_FIELD(arg0, s32 *, 0xB4) = 0;
    M2C_FIELD(arg0, s8 *, 0xB8) = 0;
    M2C_FIELD(arg0, s8 *, 0xB9) = 0;
    M2C_FIELD(arg0, s32 *, 0xBC) = 0;
    M2C_FIELD(arg0, s32 *, 0xC0) = arg1;
    if (arg1 != 0) {
        var_t7 = D_00728A64;
    } else {
        var_t7 = D_00728A58;
    }
    M2C_FIELD(arg0, s32 *, 0xC4) = var_t7;
}
