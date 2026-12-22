#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
M2C_UNK func_003560F4(void *, void *);                         /* extern */

void func_00338674(void *arg0, void *arg1) {
    func_003560F4(arg0 + 0xD0, arg1);
    M2C_FIELD(arg0, s8 *, 0x3FC) = 1;
}
