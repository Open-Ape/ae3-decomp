#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015C0F0(s32);                         /* extern */
s32 func_0015C1E8();                                /* extern */
extern s8 D_00647C90;
extern void **D_00647C94;

void func_0022D55C(void) {
    D_00647C90 = 0;
    if (D_00647C94 != NULL) {
        M2C_FIELD(*D_00647C94, void (**)(void **), 4)(D_00647C94);
        D_00647C94 = NULL;
    }
    func_0015C0F0(func_0015C1E8());
}
