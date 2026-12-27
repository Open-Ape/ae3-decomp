#include "common.h"
#include "m2c_macros.h"

M2C_UNK std_locale_initStatics(M2C_UNK, M2C_UNK);

/* Runs at program start and has the static objects of the basic locale source constructed. */
void std_locale_runInitStatics(void) {
    std_locale_initStatics(1, 0xFFFF);
}
