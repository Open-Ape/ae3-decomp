#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002BA218(s32 *);                       /* extern */
M2C_UNK func_002BB084();                            /* extern */
extern s32 D_007406A8;

void func_002BB0A8(void) {
    func_002BB084();
    D_007406A8 = 0;
    func_002BA218(&D_007406A8);
}
