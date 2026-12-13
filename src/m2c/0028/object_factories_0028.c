#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_0027E500(void *, s32, s32, s32, s32, s128, s128);
void func_0027EEBC(void *, s32);
void func_0027E5F8(void *, s32, s32, s32, s32, s128, s128);

void func_002814A0(void *owner, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s128 arg5, s128 arg6)
{
    void *entry = _Znwj(0xB0);
    func_0027E500(entry, arg1, arg2, arg3, arg4, arg5, arg6);
    func_0027EEBC(M2C_FIELD(owner, void **, 0x50), (s32)entry);
}

void func_00281544(void *owner, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s128 arg5, s128 arg6)
{
    void *entry = _Znwj(0xB0);
    func_0027E5F8(entry, arg1, arg2, arg3, arg4, arg5, arg6);
    func_0027EEBC(M2C_FIELD(owner, void **, 0x50), (s32)entry);
}
