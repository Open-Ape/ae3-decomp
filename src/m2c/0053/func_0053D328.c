#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
M2C_UNK func_002A7AF8(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006AE568;
extern M2C_UNK D_006B0318;

void func_0053D328(void *arg0) {
    M2C_UNK **temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0318;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x58);
    if (temp_s0 != NULL) {
        func_002A7AF8(temp_s0);
        func_0041A3B0(temp_s0);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AE568;
}
