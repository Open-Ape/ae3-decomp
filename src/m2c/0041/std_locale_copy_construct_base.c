#include "common.h"

/* Makes a locale that shares the data of another one; copy for derived classes. */
void std_locale_copy_construct_base(s32 **arg0, s32 **arg1) {
    s32 *temp_t6;

    temp_t6 = *arg1;
    *arg0 = temp_t6;
    *temp_t6 += 1;
}
