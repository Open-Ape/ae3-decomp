#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */

s32 func_0055D3A8(void *arg0, s32 arg1, s32 arg2) {
    void **p = M2C_FIELD(arg0, void ***, 0x38);
    if (p != NULL) {
        return M2C_FIELD(*p, s32 (**)(void **, s32, s32), 0x10)(p, arg1, arg2);
    }
    return arg2;
}
