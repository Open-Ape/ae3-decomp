#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
extern s128 D_006D3C10;

void func_001AE24C(void *arg0, void **arg1) {
    void **temp_v0;

    temp_v0 = M2C_FIELD(*arg1, void **(**)(void **, s128), 8)(arg1, D_006D3C10);
    if (temp_v0 != NULL) {
        if (M2C_FIELD(*temp_v0, s32 *, 0x58) == 3) {
            M2C_FIELD(arg0, void ***, 4) = arg1;
        }
    }
}
