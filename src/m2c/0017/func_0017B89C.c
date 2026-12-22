#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00177F70(void *);                      /* extern */
M2C_UNK func_00276F68(void *, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK D_00732080;

void func_0017B89C(s32 arg0, s32 arg1, void *arg2) {
    func_00276F68(M2C_FIELD(M2C_FIELD(arg2, void **, 8), void **, 0x14), &D_00732080, 0, 0);
    func_00177F70(arg2);
}
