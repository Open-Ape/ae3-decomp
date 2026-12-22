#include "common.h"
#include "m2c_macros.h"

f32 func_00163C88();                                /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */

void func_001643CC(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0xC0) = func_00163C88(arg0);
}
