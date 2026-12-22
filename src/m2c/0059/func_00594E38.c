#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00323A38(void *, M2C_UNK);             /* extern */
M2C_UNK func_0032D424(void *);                      /* extern */
M2C_UNK func_00595250(void *);                      /* extern */

void func_00594E38(void *arg0) {
    func_00323A38(M2C_FIELD(arg0, void **, 0x38), 0);
    func_0032D424(M2C_FIELD(arg0, void **, 0x38));
    func_00595250(M2C_FIELD(arg0, void **, 0x38));
}
