#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0029AD28(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006A5AE8;
extern M2C_UNK D_006AFEA0;
extern M2C_UNK D_006AFF38;

void func_0052A9E4(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AFEA0;
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &D_006AFF38;
    func_0029AD28(arg0 + 0x10);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A5AE8;
}
