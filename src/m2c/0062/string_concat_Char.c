#include "common.h"
#include "m2c_macros.h"

M2C_UNK string_reserve(s32, s32);
M2C_UNK string_append(s32, void **);
M2C_UNK string_appendRepeatedChar(s32, M2C_UNK, s8);

/* Creates a new string with a single character prefixed to the supplied string. */
s32 string_concat_Char(s32 arg0, s8 arg1, void **arg2) {
    string_construct(arg0);
    string_reserve(arg0, M2C_FIELD(*arg2, s32 *, -0xC) + 1);
    string_appendRepeatedChar(arg0, 1, arg1);
    string_append(arg0, arg2);
    return arg0;
}
