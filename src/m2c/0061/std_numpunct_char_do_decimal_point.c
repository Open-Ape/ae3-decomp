#include "common.h"
#include "m2c_macros.h"

/* Returns the character before the fraction of a number. */
s8 std_numpunct_char_do_decimal_point(void *arg0) {
    return M2C_FIELD(arg0, s8 *, 8);
}
