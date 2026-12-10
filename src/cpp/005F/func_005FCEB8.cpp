#include "common.h"
#include "placeholder.h"

extern "C" s32 func_003787E8__005FCEB8(s32, s32, s32, s128) __asm__("func_003787E8");
extern "C" s32 func_0037A8AC(s32);

extern "C" void func_005FCEB8(u8 *arg0, s32 arg1, s32 arg2, s128 arg3) {
    if (func_0037A8AC(arg1) != 0) {
        func_003787E8__005FCEB8(FIELD(arg0, s32, 0x48), arg1, arg2, arg3);
    }
}
