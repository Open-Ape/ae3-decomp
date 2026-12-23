#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AA318;
extern s8 D_0072C858;
extern M2C_UNK *D_0072CD98;

M2C_UNK **func_004BBC44(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072C858 == 0) {
        D_0072CD98 = &D_006AA318;
        D_0072C858 = 1;
    }
    return &D_0072CD98;
}
