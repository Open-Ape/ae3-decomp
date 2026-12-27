#include "common.h"
#include "m2c_macros.h"

/* Returns the character before the fraction of an amount in the international currency format. */
s8 std_moneypunct_char_international_do_decimal_point(void *arg0) {
    return M2C_FIELD(arg0, s8 *, 8);
}
