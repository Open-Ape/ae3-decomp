#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023CF94(void *);                      /* extern */
M2C_UNK func_00353704(void *);                      /* extern */

void func_005A022C(void *arg0) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(*M2C_FIELD(arg0, void ***, 4), void **, 0xFC);
    if (M2C_FIELD(temp_a0, s32 *, 0x140) != 0) {
        func_0023CF94(temp_a0);
    }
    func_00353704(arg0 + 0x80);
    func_00353704(arg0 + 0x9C);
}
