#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */

s32 func_001A69CC(void *arg0) {
    void (***p)(void *);

    p = M2C_FIELD(arg0, void (****)(void *), 8);
    if (p != NULL) {
        (**p)(p);
    }
    return 1;
}
