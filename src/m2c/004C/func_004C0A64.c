#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9A60;
extern s8 D_0072CCE0;
extern M2C_UNK *D_0072CD78;

M2C_UNK **func_004C0A64(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CCE0 == 0) {
        D_0072CD78 = &D_006A9A60;
        D_0072CCE0 = 1;
    }
    return &D_0072CD78;
}
