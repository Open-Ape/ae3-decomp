#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EE898(s128 *);                      /* extern */
M2C_UNK func_0035AB88(s128 *, M2C_UNK *);           /* extern */
extern M2C_UNK D_006DC358;

s32 func_001EDEC0(void) {
    u8 sp[0x20];
    func_0035AB88(sp, &D_006DC358);
    func_001EE898(sp);
    return 1;
}
