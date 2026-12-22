#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
extern M2C_UNK D_006A6AA8;
extern M2C_UNK D_006A7740;
extern s8 D_0072C878;
extern M2C_UNK *D_0072CBE0;

void func_0017FC2C(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A7740;
    if (D_0072C878 == 0) {
        D_0072CBE0 = &D_006A6AA8;
        D_0072C878 = 1;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 8) = &D_0072CBE0;
}
