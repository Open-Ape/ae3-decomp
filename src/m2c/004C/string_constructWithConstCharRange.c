#include "common.h"
#include "m2c_macros.h"

s32 string_S_construct_constCharRange(s32, s32, s32, M2C_UNK);

/* Constructs a string from a read-only character range specified by its start and one-past-the-end pointers. */
void string_constructWithConstCharRange(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    *arg0 = string_S_construct_constCharRange(arg1, arg2, arg3, 0);
}
