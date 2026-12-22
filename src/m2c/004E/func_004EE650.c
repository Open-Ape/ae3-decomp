#include "common.h"
#include "m2c_macros.h"

s32 func_00281870(s32);                             /* extern */
M2C_UNK func_002819FC(s32);                         /* extern */
M2C_UNK func_00288798();                            /* extern */
M2C_UNK func_0038BE20(M2C_UNK *);                   /* extern */
s32 func_004EE6B8(s32);                             /* extern */
extern M2C_UNK D_00647C40;
extern u8 D_0073B654;

s32 func_004EE650(s32 arg0) {
    func_0038BE20(&D_00647C40);
    func_00288798();
    if (D_0073B654 != 0) {
        return func_004EE6B8(arg0);
    }
    func_002819FC(func_00281870(arg0));
    return 0;
}
