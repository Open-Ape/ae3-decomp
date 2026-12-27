#include "common.h"

/* Goes through all keys without doing anything with them; probably printed them once for the developers. */
void TextKeyList_walk(void **arg0) {
    u32 temp_v0;
    u32 var_t6;

    temp_v0 = TextKeyList_getCount(arg0);
    if (temp_v0 != 0) {
        var_t6 = 0;
        do {
            var_t6 += 1;
        } while (var_t6 < temp_v0);
    }
}
