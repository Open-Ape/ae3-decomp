#include "common.h"
#include "m2c_macros.h"

void **func_0041B800();
M2C_UNK func_005D8848();

void func_003759DC(void ***arg0) {
    u8 sp[0x10];
    void **temp_v0;

    temp_v0 = func_0041B800(0xC);
    func_005D8848(temp_v0, sp);
    *arg0 = temp_v0;
}
