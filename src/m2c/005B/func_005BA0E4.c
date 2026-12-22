#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                   /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A8A68;

void func_005BA0E4(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0x80) = &D_006A8A68;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A2E98;
    func_0041A3B0(arg0);
    return;
}
