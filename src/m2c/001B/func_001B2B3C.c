#include "common.h"
#include "m2c_macros.h"

s32 func_0018B5E8(void *, M2C_UNK);                 /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
extern M2C_UNK D_006ACCF8;
extern s128 D_00734E00;
extern s8 D_007350B0;
extern M2C_UNK *D_007351A8;

void func_001B2B3C(s32 arg0, s32 arg1, void *arg2) {
    if (D_007350B0 == 0) {
        D_007350B0 = 1;
        D_007351A8 = &D_006ACCF8;
    }
    M2C_FIELD(arg2, s32 *, 0x5EC) = 0;
    M2C_FIELD(arg2, s8 *, 0x5F0) = 0;
    M2C_FIELD(arg2, s128 **, 0x5E4) = &D_00734E00;
    M2C_FIELD(arg2, s8 *, 0x5F2) = 0;
    M2C_FIELD(arg2, M2C_UNK ***, 0x5FC) = &D_007351A8;
    func_0018B5E8(arg2 + 0x608, 3);
}
