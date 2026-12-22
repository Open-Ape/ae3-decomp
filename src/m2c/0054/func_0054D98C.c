#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
s32 func_0042D528(s32, M2C_UNK *);                  /* extern */
extern M2C_UNK D_006FC518;

s32 func_0054D98C(void *arg0, s32 arg1) {
    if (func_0042D528(arg1, &D_006FC518) != 0) {
        M2C_FIELD(arg0, s8 *, 0x30) = 1;
    }
    return 1;
}
