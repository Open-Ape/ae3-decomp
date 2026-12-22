#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001658EC(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006A5F28;
extern M2C_UNK D_006A60B8;

void func_0016BA0C(M2C_UNK **arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A60B8;
    func_001658EC(M2C_FIELD(arg0, M2C_UNK ***, 0x17C));
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A5F28;
    func_001658EC(arg0);
}
