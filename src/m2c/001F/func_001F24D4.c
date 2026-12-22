#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F25D0();            /* extern */
void *func_0041B800(s32);                       /* extern */
void func_004D00D4(void *);                      /* extern */
void func_004D00DC(void *, void *, s32);     /* extern */

void func_001F24D4(void **arg0) {
    u8 sp[0x10];
    void *temp_v0;

    temp_v0 = func_0041B800(0x28);
    func_004D00DC(temp_v0, sp, 0);
    func_004D00D4(sp);
    *arg0 = temp_v0;
    func_001F25D0(arg0, 2);
}
