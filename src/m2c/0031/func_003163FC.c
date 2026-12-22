#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
extern s128 D_00708240;

s32 func_003163FC(void **arg0) {
    void **r;
    r = M2C_FIELD(*arg0, void **(**)(void *, s128), 8)(arg0, D_00708240);
    return (M2C_FIELD(*r, s32 (**)(void *), 0)(r) == 0) ? 3 : 5;
}
