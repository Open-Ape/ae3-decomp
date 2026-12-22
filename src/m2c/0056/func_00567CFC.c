#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B3B8(void *);                      /* extern */
M2C_UNK func_00275C90(void *);                      /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A8A68;
extern M2C_UNK D_006B1100;

void func_00567CFC(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1100;
    func_00275C90(arg0 + 0x110);
    func_0020B3B8(arg0 + 0x100);
    M2C_FIELD(arg0, M2C_UNK **, 0xC0) = &D_006A8A68;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A2E98;
    func_0041A3B0(arg0);
}
