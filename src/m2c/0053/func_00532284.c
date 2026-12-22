#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
M2C_UNK func_0036C308();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B01B8;

void func_00532284(M2C_UNK **arg0) {
    *arg0 = &D_006B01B8;
    func_0036C308(arg0);
    func_0041A3B0(arg0);
}
