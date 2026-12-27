#include "common.h"

/* During option lookup, reports a prefix match when the next byte of the list entry is zero after one or more matching
 * bytes. */
s32 textList_matchesPrefix(s8 *a, s8 *b) {
    while (*a == *b) {
        a++;
        b++;
        if (*a == 0) {
            return 1;
        }
    }
    return 0;
}
