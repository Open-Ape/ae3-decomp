#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
M2C_UNK func_003214CC();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B1F40;

void func_005894C4(M2C_UNK **arg0) {
    *arg0 = &D_006B1F40;
    func_003214CC(arg0);
    func_0041A3B0(arg0);
}
