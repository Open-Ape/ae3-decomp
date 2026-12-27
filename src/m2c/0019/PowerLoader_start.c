#include "common.h"
#include "m2c_macros.h"

/* Calls the sequence reset hook at process startup. */
s32 PowerLoader_start(void **arg0) {
    M2C_FIELD(*arg0, M2C_UNK (**)(void **), 0xC8)(arg0);
    return 0;
}
