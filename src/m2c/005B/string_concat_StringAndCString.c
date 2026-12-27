#include "common.h"
#include "m2c_macros.h"

s32 strlen(s32);
M2C_UNK string_constructCopy();
M2C_UNK string_appendCharsN(s32, s32, s32);

/* Library code: operator+ of a string and a C text, used for the paths of the sound files. */
s32 string_concat_StringAndCString(s32 arg0, s32 arg1, s32 arg2) {
    string_constructCopy(arg0, arg1);
    string_appendCharsN(arg0, arg2, strlen(arg2));
    return arg0;
}
