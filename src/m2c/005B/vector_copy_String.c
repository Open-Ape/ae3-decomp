#include "common.h"
#include "m2c_macros.h"

M2C_UNK string_assign();

/* Copies a range of strings over existing ones and returns the end of the copy; used when the log texts are erased. */
s32 *vector_copy_String(s32 *first, s32 *last, s32 *result) {
    s32 n;
    for (n = last - first; n > 0; --n) {
        string_assign(result, first);
        ++first;
        ++result;
    }
    return result;
}
