/* matching device: -Os -G0 -fno-schedule-insns for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
s32 func_0034C9A8(void *, s32);
extern s32 D_00697158;
extern s32 D_006B22C0;

void *func_00329A00(void *owner)
{
    void *obj;
    void *result;
    s32 base;

    obj = _Znwj(0x1B0);
    func_0034C9A8(obj, M2C_FIELD(owner, s32 *, 4));
    base = D_00697158;
    M2C_FIELD(obj, void **, 0x194) = owner;
    result = obj;
    M2C_FIELD(obj, void **, 0x1A4) = 0;
    M2C_FIELD(result, s32 **, 0) = &D_006B22C0;
    M2C_FIELD(result, s32 *, 0x14C) = base + 0xF0;
    {
        /* matching device: keep the first flag in t7 until its byte store. */
        register s8 value asm("t7") = 1;
        __asm__("" : "+r"(value));
        M2C_FIELD(result, s8 *, 0x198) = value;
    }
    M2C_FIELD(result, s8 *, 0x17D) = 1;
    return result;
}
