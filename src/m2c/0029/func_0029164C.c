#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002AF028(s32, s32);                    /* extern */
M2C_UNK printf(M2C_UNK *);                   /* extern */
extern s32 D_006AFAD0;
extern M2C_UNK D_006EF900;

void func_0029164C(s32 arg0, s32 arg1) {
    printf(&D_006EF900);
    if (D_006AFAD0 != 0) {
        func_002AF028(D_006AFAD0, arg1);
    }
}
