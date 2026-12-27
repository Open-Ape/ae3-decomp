#include "common.h"
#include "m2c_macros.h"

s32 setlocale(M2C_UNK, s32);
M2C_UNK strftime(s32, s32, s32, M2C_UNK);

/* Formats a calendar time into a bounded character buffer using the time facet's locale and format string. */
void std_timepunct_char_M_put(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_s2;

    temp_s2 = setlocale(0, M2C_FIELD(arg0, s32 *, 0xC));
    strftime(arg1, arg2, arg3, (arg4));
    setlocale(0, temp_s2);
}
