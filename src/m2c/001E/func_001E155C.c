#include "common.h"
#include "m2c_macros.h"

void func_001E0FD4(void *, s32);             /* extern */
s32 func_00370488(void *);                      /* extern */
void *func_0041B800(s32);                   /* extern */
M2C_UNK func_004C6C08();          /* extern */
extern M2C_UNK **D_0063F8EC;

s32 func_001E155C(s32 arg0) {
    s32 sp0;
    void *p;

    p = func_0041B800(0x60);
    func_001E0FD4(p, arg0);
    sp0 = func_00370488(p);
    func_004C6C08((u8 *)D_0063F8EC + 0xC, &sp0);
    return sp0;
}
