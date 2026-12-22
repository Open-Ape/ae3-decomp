#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A80A0;
extern s8 D_0072CE08;
typedef struct { void *p; s32 x; } S_D010;
extern S_D010 D_0072D010;

S_D010 *func_004A7418(void) {
    if (D_0072CE08 == 0) {
        D_0072D010.p = &D_006A80A0;
        D_0072D010.x = 0;
        D_0072CE08 = 1;
    }
    return &D_0072D010;
}
