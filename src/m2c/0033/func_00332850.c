#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);
M2C_UNK func_0033C35C();

void func_00332850(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x74) = 0;
    func_0033C35C(arg0, 0);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 0x20)(arg0);
}
