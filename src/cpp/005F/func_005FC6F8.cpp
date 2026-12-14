#include "common.h"
#include "placeholder.h"

extern "C" int func_00221644(void);
extern "C" s32 func_0032D214(...);
extern "C" s32 func_003787E8(s32, s32, s32, s128);

extern "C" void func_005FC6F8(u8 *arg0, s32 arg1, s32 arg2, s128 arg3) {
    func_00221644();
    s32 r = func_0032D214();
    if ((r ^ arg1) == 0) {
        func_003787E8(FIELD(arg0, s32, 0x40), arg1, arg2, arg3);
    }
}
