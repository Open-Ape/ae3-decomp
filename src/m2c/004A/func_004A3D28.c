#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A7148;
extern s8 D_0072CA48;
extern M2C_UNK *D_0072CAE8;

M2C_UNK **func_004A3D28(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CA48 == 0) {
        D_0072CAE8 = &D_006A7148;
        D_0072CA48 = 1;
    }
    return &D_0072CAE8;
}
