#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);
int func_0057D3A8(void *arg0, void *arg1, s32 *arg2, s32 arg3);

int func_0057D25C(void *arg0, s32 arg1) {
    int result = func_0057D3A8(arg0 + 8, arg0, arg0 + 0x10, arg1);

    if (result != 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 4), s8 *, 0x52) = 0;
    }
    return result;
}
