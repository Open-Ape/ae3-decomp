#include "common.h"
#include "m2c_macros.h"

s32 func_001EEE34();                                /* extern */
M2C_UNK func_001F0268(s32);                         /* extern */
s32 func_003704E8(s32);                             /* extern */
extern void **D_0063F9B4;

void func_001EF028(void) {
    func_001F0268(func_003704E8(func_001EEE34()));
    func_001EEFE4();
    if (D_0063F9B4 != NULL) {
        M2C_FIELD(*D_0063F9B4, void (**)(void **), 4)(D_0063F9B4);
    }
    D_0063F9B4 = NULL;
}
