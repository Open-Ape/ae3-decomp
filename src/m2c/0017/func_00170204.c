#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001728F8(void *, M2C_UNK);             /* extern */
M2C_UNK func_0018B5E8(void *, M2C_UNK);             /* extern */

void func_00170204(void *arg0) {
    func_0018B5E8(M2C_FIELD(arg0, void **, 4) + 0x554, 1);
    func_001728F8(M2C_FIELD(arg0, void **, 4), 0xA);
}
