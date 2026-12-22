#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
M2C_UNK func_0036EE10();                            /* extern */
extern M2C_UNK D_006A5AE8;
extern M2C_UNK D_006B0110;

void func_0052DEB8(M2C_UNK **arg0) {
    *arg0 = &D_006B0110;
    func_0036EE10();
    *arg0 = &D_006A5AE8;
}
