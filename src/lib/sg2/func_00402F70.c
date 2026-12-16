#include "common.h"
#include "m2c_macros.h"

s32 DIntr();
void func_003FC900();
s32 func_004010B0();
s32 func_00402AB0();
s32 func_00402FF8();
s32 func_0043FBF0();

s32 func_00402F70(s32 arg0) {
    s32 value;
    s32 state = DIntr();
    if (!func_00402AB0(arg0)) {
        if (state)
            func_0043FBF0();
        return -1;
    }
    func_004010B0(arg0);
    func_003FC900(arg0);
    value = func_00402FF8(arg0);
    if (state)
        func_0043FBF0();
    return value;
}
