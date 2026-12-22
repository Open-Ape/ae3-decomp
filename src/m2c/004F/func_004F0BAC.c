#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00202CD4();                            /* extern */
M2C_UNK func_00234F7C();                            /* extern */
M2C_UNK func_0024B820(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_002857E8();                            /* extern */
M2C_UNK func_002906FC();                            /* extern */
extern M2C_UNK D_006E7448;

void func_004F0BAC(void) {
    func_0024B820(&D_006E7448, 0x80000080);
    func_002906FC();
    func_002857E8();
    func_00234F7C();
    func_00202CD4();
}
