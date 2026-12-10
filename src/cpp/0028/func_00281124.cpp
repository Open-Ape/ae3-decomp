#include "common.h"
#include "placeholder.h"

extern "C" s32 func_00279284__00281124(s32, s128) __asm__("func_00279284");
extern "C" s32 func_002792DC__00281124(s32) __asm__("func_002792DC");
extern "C" s32 func_00279464__00281124(s32) __asm__("func_00279464");

extern "C" void func_00281124(u8 *arg0, s128 arg1) {
    func_002792DC__00281124(FIELD(arg0, s32, 0x30));
    func_00279284__00281124(FIELD(arg0, s32, 0x30), arg1);
    func_00279464__00281124(FIELD(arg0, s32, 0x30));
}
