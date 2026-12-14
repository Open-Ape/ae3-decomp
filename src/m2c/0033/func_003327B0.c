#include "common.h"

extern u8 D_0070DFD8[];
s32 func_00350970(void);
void func_00350C18(void *self, void *name, s32 arg2, s32 arg3, s32 arg4);

void *func_003327B0(void *self, s32 arg1)
{
    register void *obj asm("$16") = self; /* matching device: register pins (s0/s1) */
    register s32 value asm("$17") = arg1;
    __asm__("" : "+r"(obj), "+r"(value)); /* matching device: makes the pins take effect */

    func_00350C18(obj, D_0070DFD8, func_00350970(), -1, value);
    return obj;
}
