#include "common.h"
#include "m2c_macros.h"

s32 textList_matchesPrefix();

/* When reading enemy options, returns the index of the first matching prefix or -1 if the list has no match. */
s32 textList_findPrefix(s8 **arg0, s8 *arg1) {
    s32 i;
    for (i = 0; arg0[i] != NULL; i++) {
        if (textList_matchesPrefix(arg0[i], arg1) != 0) {
            return i;
        }
    }
    return -1;
}
