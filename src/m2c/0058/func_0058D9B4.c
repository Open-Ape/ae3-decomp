#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00323A38(void *, M2C_UNK);             /* extern */
M2C_UNK func_00328048(void *);                      /* extern */

void func_0058D9B4(void *arg0) {
    func_00323A38(M2C_FIELD(arg0, void **, 0x38), 0);
    func_00328048(M2C_FIELD(arg0, void **, 0x38));
}
