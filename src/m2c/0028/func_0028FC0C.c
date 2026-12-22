#include "common.h"
#include "m2c_macros.h"

void func_0028F4E4(void *);
void *func_0041B800(s32);
void func_005229FC(void *);
void func_00522A04(void *, void *);
extern void *D_00691FC8;
extern u8 D_00691FD0;

void func_0028FC0C(void) {
    u8 sp[0x10];
    void *temp_v0;

    if (D_00691FD0 != 0) {
        if (D_00691FC8 == NULL) {
            temp_v0 = func_0041B800(0x18);
            func_00522A04(temp_v0, sp);
            func_005229FC(sp);
            M2C_FIELD(temp_v0, s32 *, 0xC) = 0;
            M2C_FIELD(temp_v0, s32 *, 0x10) = 0;
            M2C_FIELD(temp_v0, s32 *, 0x14) = 0;
            D_00691FC8 = temp_v0;
        }
        func_0028F4E4(D_00691FC8);
        D_00691FD0 = 0;
    }
}
