#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0033C35C(s32, M2C_UNK);                /* extern */
M2C_UNK func_00351358(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern s32 D_00697178;
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B2950;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    *arg0 = &D_006B2950;
    if (D_00697178 != 0) {
        func_0033C35C(D_00697178, 1);
    }
    *arg0 = &D_006B1BC0;
    func_00351358(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_00595AF8(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_00595B50(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
