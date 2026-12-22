#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0031B13C(void *);                      /* extern */
M2C_UNK func_0031B15C(void *);                      /* extern */
M2C_UNK func_0033CBF0(void *, M2C_UNK);             /* extern */

void func_00344D30(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x2E4), void **, 4), void **, 4);
    func_0031B13C(M2C_FIELD(temp_s0, void **, 8));
    func_0031B13C(M2C_FIELD(temp_s0, void **, 8) + 0x160);
    M2C_FIELD(M2C_FIELD(temp_s0, void **, 8), s8 *, 0x2B0) = 0;
    func_0031B15C(M2C_FIELD(temp_s0, void **, 8));
    func_0033CBF0(arg0, 0);
}
