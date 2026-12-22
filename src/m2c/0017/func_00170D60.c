#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);     /* extern */

void func_00170D60(void *arg0, s32 arg1) {
    void (***p)(void *, s32, s32);

    p = M2C_FIELD(arg0, void (****)(void *, s32, s32), 8);
    if (p != NULL) {
        (**p)(p, arg1, M2C_FIELD(arg0, s32 *, 4));
    }
}
