#include "common.h"
#include "m2c_macros.h"

M2C_UNK std_localeInst_initStatics(M2C_UNK, M2C_UNK);

/* Runs at program start and has the ids of the locale component templates constructed. */
void std_localeInst_runInitStatics(void) {
    std_localeInst_initStatics(1, 0xFFFF);
}
