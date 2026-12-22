#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
extern M2C_UNK D_006A6AA8;
extern M2C_UNK D_006A7798;
extern s8 D_0072C828;
extern M2C_UNK *D_0072C980;

void func_0017F938(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A7798;
    if (D_0072C828 == 0) {
        D_0072C980 = &D_006A6AA8;
        D_0072C828 = 1;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 8) = &D_0072C980;
}
