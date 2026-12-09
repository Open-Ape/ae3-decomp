#include "common.h"

extern "C" s32 func_0026A854__0026B278(...) __asm__("func_0026A854");
extern "C" s32 func_0026AD4C__0026B278(s32, s32, s32, s128) __asm__("func_0026AD4C");

extern "C" void func_0026B278(s32 arg0, s32 arg1, s32 arg2, s128 arg3) {
    func_0026AD4C__0026B278(func_0026A854__0026B278(), arg1, arg2, arg3);
}
