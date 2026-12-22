#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */

s32 func_001B7010(void *arg0) {
    void **temp_a0;

    temp_a0 = M2C_FIELD(arg0, void ***, 0x5A4);
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0x44)(temp_a0, arg0 + 0x5A4);
    return 0;
}
