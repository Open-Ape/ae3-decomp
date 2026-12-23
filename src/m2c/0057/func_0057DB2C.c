#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);
int func_0057EE14(void *, void *, void *, s32);

int func_0057DB2C(void *arg0, s32 arg1) {
    int result = func_0057EE14(arg0 + 8, arg0, arg0 + 0x10, arg1);

    if (result != 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 4), s8 *, 0x52) = 0;
    }
    return result;
}
