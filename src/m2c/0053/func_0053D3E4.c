#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_002A7A24(void **, s32, s32, s32, u8, u8);
void func_002A7B54(s32 *);

void func_0053D3E4(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, u8 *, 5) != 0) {
        if (M2C_FIELD(arg0, void **, 0x58) == 0) {
            temp_v0 = _Znwj(4);
            /* matching device: prepare the second member address first. */
            register s32 a asm("a1") = (s32)arg0 + 0x10;
            register s32 b asm("a2") = (s32)arg0 + 0x30;
            __asm__("" : "+r"(a) : "r"(b));
            func_002A7A24(temp_v0, a, b, 0, M2C_FIELD(arg0, u8 *, 0x54), 1);
            M2C_FIELD(arg0, void **, 0x58) = temp_v0;
        }
        func_002A7B54(M2C_FIELD(arg0, void **, 0x58));
    }
}
