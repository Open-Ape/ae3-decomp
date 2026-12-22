#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378B88(M2C_UNK *);                   /* extern */
M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */
M2C_UNK func_004DB5F0(void *);                      /* extern */
M2C_UNK func_004DB784(void *);                      /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A32A8;
extern M2C_UNK D_006ADB78;
extern M2C_UNK D_006ADC78;

void func_004DBCD0(void *arg0) {
    M2C_UNK *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006ADB78;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 0x434);
    if (temp_s0 != NULL) {
        func_00378B88(temp_s0);
        func_0041A3B0(temp_s0);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0x460) = &D_006ADC78;
    func_004DB5F0(arg0 + 0x7A0);
    M2C_FIELD(arg0, M2C_UNK **, 0x460) = &D_006A32A8;
    func_004DB784(arg0 + 0x58);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A2E98;
}
