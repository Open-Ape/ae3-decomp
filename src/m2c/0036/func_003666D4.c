#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003661B0();                            /* extern */
M2C_UNK func_00366354();                            /* extern */
M2C_UNK func_003664E8();                            /* extern */
extern s8 D_006980F0;
extern s8 D_006980FC;

void func_003666D4(void) {
#ifndef VERSION_SCPS_15096
    D_006980F0 = 1;
#endif
    D_006980FC = 0;
    func_003664E8();
    func_003661B0();
    func_00366354();
}
