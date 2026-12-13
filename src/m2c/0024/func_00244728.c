#include "common.h"
s32 func_002399D0();
s32 func_0024586C();
s32 func_00284178();

void func_00244728(s32 *arg0, u8 arg1)
{
    if (func_00284178() != 0) {
        return;
    }
    func_0024586C(*arg0);
    if (!(arg1)) {
        return;
    }
    func_002399D0(*arg0 + 0xC);
}
