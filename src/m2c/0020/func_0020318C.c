#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020383C();                            /* extern */
M2C_UNK func_00203A74();                            /* extern */
extern M2C_UNK **D_006477E8;
extern s32 D_0064991C;

void func_0020318C(void) {
    if ((M2C_FIELD(D_006477E8, M2C_UNK **, 0) == NULL) && (M2C_FIELD(D_006477E8, s32 *, 4) == 1) && (D_0064991C != 0)) {
        func_00203154(D_0064991C);
        func_0020383C();
        func_00203A74();
    }
}
