#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9208;
extern s8 D_0072C8A0;
extern M2C_UNK *D_0072D358;

M2C_UNK **func_004B55AC(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072C8A0 == 0) {
        D_0072D358 = &D_006A9208;
        D_0072C8A0 = 1;
    }
    return &D_0072D358;
}
