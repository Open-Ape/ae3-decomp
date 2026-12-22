#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */

void func_00313A74(void *arg0, f32 fparg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), f32 *, 0x100) = (f32) (fparg0 * M2C_FIELD(arg0, f32 *, 0x20));
}
