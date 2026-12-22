#include "common.h"
#include "m2c_macros.h"

void (**func_00498AB8(M2C_UNK))();                  /* extern */
void func_001169DC();  /* static */
extern void *D_006A59F8;

void func_00116970(s32 *arg0, s32 arg1) {
    s32 i;
    if (arg1 < M2C_FIELD(D_006A59F8, s32 *, 0xC)) {
        for (i = 0; i < 4; i++) {
            func_001169DC(arg0, i, arg1);
        }
    }
}
