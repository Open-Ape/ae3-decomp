#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003622A8(s32, M2C_UNK);                /* extern */
s32 func_0037052C(s32);                             /* extern */
M2C_UNK func_0038BE60(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK func_0038DA5C(s32, M2C_UNK);                /* extern */
extern M2C_UNK D_00292988;
extern M2C_UNK D_00692010;
extern s8 D_0069201C;
extern s32 *D_0069202C;
extern s32 D_0073FDD0;

void func_00292D74(void) {
    func_0038DA5C(*D_0069202C, 4);
    D_0069201C = 0;
    if (func_0037052C(D_0073FDD0) & 0xFF) {
        func_003622A8(D_0073FDD0, 1);
    }
    func_0038BE60(&D_00692010, &D_00292988);
}
