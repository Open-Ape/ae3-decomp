#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035D940();                            /* extern */
M2C_UNK func_0035FE34();                   /* extern */
M2C_UNK func_0035FE78();                   /* extern */
M2C_UNK func_0036EDE8();                       /* extern */
M2C_UNK *func_0041B800();             /* extern */
extern void *D_00697F10;
extern s32 *D_00697F24;
extern s32 *D_00697F28;
extern M2C_UNK *D_006B3EB0;

void func_003631CC(void) {
    M2C_UNK *temp_v0;

#ifdef VERSION_SCPS_15096
    D_00697F24 = NULL;
    D_00697F28 = NULL;
#else
    func_0036EDE8(D_00697F24);
    D_00697F24 = NULL;
    func_0036EDE8(D_00697F28);
    D_00697F28 = NULL;
#endif
    if (D_006B3EB0 == NULL) {
        temp_v0 = func_0041B800(0x34);
        func_00361AD4(temp_v0);
        D_006B3EB0 = temp_v0;
    }
    if (D_00697F10 == NULL) {
        func_0035FE34(D_006B3EB0);
    }
    func_0035FE78(D_006B3EB0);
    func_0035D940();
}
