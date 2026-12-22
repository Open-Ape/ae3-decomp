#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */

void func_001A9CF0(void *arg0, s32 arg1) {
    void (***obj)(void *, s32, s32);

    obj = M2C_FIELD(arg0, void (****)(void *, s32, s32), 8);
    if (obj != NULL) {
        (**obj)(obj, arg1, M2C_FIELD(arg0, s32 *, 4));
    }
}
