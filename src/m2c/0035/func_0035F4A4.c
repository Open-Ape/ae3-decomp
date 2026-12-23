#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035F464();
M2C_UNK SleepThread();

void func_0035F4A4(void) {
loop_1:
    SleepThread();
    func_0035F464();
    goto loop_1;
}
