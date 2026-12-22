#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0024B828(M2C_UNK *);                   /* extern */
M2C_UNK func_002874B4(s32);                         /* extern */
M2C_UNK func_00290768();                            /* extern */
extern void *D_00649434;
extern M2C_UNK D_00702DB8;

void func_00555534(void) {
    func_002874B4(M2C_FIELD(D_00649434, s32 *, 0x28));
    func_00290768();
    func_0024B828(&D_00702DB8);
}
