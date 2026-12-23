#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AA370;
extern s8 D_0072C8C8;
extern M2C_UNK *D_0072D090;

M2C_UNK **func_004BB934(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072C8C8 == 0) {
        D_0072D090 = &D_006AA370;
        D_0072C8C8 = 1;
    }
    return &D_0072D090;
}
