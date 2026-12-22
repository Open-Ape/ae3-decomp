#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8(M2C_UNK **);                  /* extern */
M2C_UNK func_00203244(M2C_UNK);                     /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006A46B8;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    *arg0 = &D_006A46B8;
    func_00203244(0);
    func_00103CE8(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_0046A1BC(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_0046A1F8(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
