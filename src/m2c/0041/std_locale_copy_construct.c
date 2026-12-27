#include "common.h"

/* Creates a copy of a locale that shares its implementation and keeps it alive. */
void std_locale_copy_construct(s32 **arg0, s32 **arg1) {
    s32 *temp_t6;

    temp_t6 = *arg1;
    *arg0 = temp_t6;
    *temp_t6 += 1;
}
