#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035BD40(s32);                         /* extern */
M2C_UNK func_00366614();                            /* extern */
M2C_UNK func_003678E0(s32);                         /* extern */
M2C_UNK func_00368AB4(s32);                         /* extern */
M2C_UNK func_00369078(s32);                         /* extern */
M2C_UNK func_00369310(s32, M2C_UNK);                /* extern */
M2C_UNK func_00369964(s32, M2C_UNK);                /* extern */
M2C_UNK func_003FD170();                            /* extern */
extern s32 D_00697D4C;
extern void *D_00697F10;
extern s32 D_006981A8;
extern s32 D_006981C8;
extern s32 D_006981D0;
extern s32 D_006981D8;

void func_0035FD80(void) {
    M2C_FIELD(D_00697F10, s32 *, 0x10) = (s32) (M2C_FIELD(D_00697F10, s32 *, 0x10) + 1);
    func_003FD170();
#ifdef VERSION_SCPS_15096
    func_00369310(D_006981D0, 0);
    func_00369078(D_006981D0);
    func_00369964(D_006981D8, 0);
    func_0035BD40(D_00697D4C);
    func_00368AB4(D_006981C8);
    func_003678E0(D_006981A8);
#else
    if (D_006981D0 != 0) {
        func_00369310(D_006981D0, 0);
        func_00369078(D_006981D0);
    }
    if (D_006981D8 != 0) {
        func_00369964(D_006981D8, 0);
    }
    if (D_00697D4C != 0) {
        func_0035BD40(D_00697D4C);
    }
    if (D_006981C8 != 0) {
        func_00368AB4(D_006981C8);
    }
    if (D_006981A8 != 0) {
        func_003678E0(D_006981A8);
    }
#endif
    func_00366614();
}
