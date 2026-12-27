#include "common.h"
#include "m2c_macros.h"

M2C_UNK string_assign();

/* Copies strings of a list that is only read over existing ones and returns the end of the copy; used when the words
 * of a command are replaced. */
s32 *vector_copyConst_String(s32 *arg0, s32 *arg1, s32 *arg2) {
    s32 n;

    for (n = arg1 - arg0; n > 0; n--) {
        string_assign(arg2, arg0);
        arg0++;
        arg2++;
    }
    return arg2;
}
