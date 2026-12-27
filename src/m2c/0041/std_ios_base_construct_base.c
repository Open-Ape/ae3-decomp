#include "common.h"
#include "m2c_macros.h"

void std_locale_construct();

/* Initializes the locale and empty callback and storage pointers in the base of a new stream. */
void std_ios_base_construct_base(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    std_locale_construct(arg0 + 0xA8);
    M2C_FIELD(var_s0, s32 *, 0xC) = 0;
    M2C_FIELD(var_s0, s32 *, 0xA0) = 0;
}
