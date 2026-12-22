#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */

f32 func_00313B20(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0), f32 *, 0x100) * M2C_FIELD(arg0, f32 *, 0x24);
}
