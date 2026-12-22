#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00189A2C(void *, M2C_UNK);             /* extern */
M2C_UNK func_0018B5E8(void *, M2C_UNK);             /* extern */

void func_001A2A90(void *arg0) {
    func_0018B5E8(M2C_FIELD(arg0, void **, 4) + 0x474, 1);
    func_00189A2C(M2C_FIELD(arg0, void **, 4), 3);
}
