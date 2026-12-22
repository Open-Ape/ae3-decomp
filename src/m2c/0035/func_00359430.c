#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                  /* extern */

void func_00359430(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 4) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(), 0xC)();
    }
    func_0041A3B0(M2C_FIELD(arg0, M2C_UNK ***, 4));
}
