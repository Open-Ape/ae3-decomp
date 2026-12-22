#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006B0988;

void func_002F124C(void *arg0) {
    func_002EB4F0(arg0);
    M2C_FIELD(arg0, s8 *, 0x2D30) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0988;
}
