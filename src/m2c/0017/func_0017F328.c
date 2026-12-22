#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
extern M2C_UNK D_006A6AA8;
extern M2C_UNK D_006A7848;
extern s8 D_0072C868;
extern M2C_UNK *D_0072CB18;

void func_0017F328(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A7848;
    if (D_0072C868 == 0) {
        D_0072CB18 = &D_006A6AA8;
        D_0072C868 = 1;
    }
    M2C_FIELD(arg0, M2C_UNK ***, 8) = &D_0072CB18;
}
