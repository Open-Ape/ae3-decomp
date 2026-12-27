#include "common.h"

/* Whether there is a request; it is used up by the question. */
u8 RequestFlag_take(u8 *arg0) {
    u8 temp_t7;

    temp_t7 = *arg0;
    if (temp_t7 != 0) {
        *arg0 = 0;
    }
    return temp_t7;
}
