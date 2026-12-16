#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
void func_0020BD78(void *, M2C_UNK, f32);
/* Name constructor with explicit destination storage. */
void func_0035AB88(void *, const void *);
void func_00378100();
void func_003781D0();
void func_0037A6DC(void *, f32);
f32 func_0037A6E4();
void func_0037A738(M2C_UNK **, f32);
extern M2C_UNK D_006B5788;
extern M2C_UNK D_00719450;

void func_005E6DAC(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;
    s32 var_t6;
    void *temp_a0;

    temp_s0 = arg0 + 0x40;
    func_0037A738(temp_s0, 1.0f);
    /* matching device: keep the surrounding instructions in order. */
    __asm__ volatile("" ::: "memory");
    if (func_0037A6E4(temp_s0) > 0.1f) {
        var_t6 = 1;
        if (!(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), f32 *, 0x1D4) > 0.1f)) {
            var_t6 = 0;
        }
        if (var_t6 & 0xFF) {
            temp_s0_2 = _Znwj(0x50);
            func_0035AB88(sp, &D_00719450);
            {
                /* matching device: keep the a0 argument live during call setup. */
                register __typeof__(temp_s0_2) arg asm("a0") = temp_s0_2;
                __asm__("" : "+r"(arg));
                func_00378100(arg, sp);
            }
            *temp_s0_2 = &D_006B5788;
            func_0037A6DC((u8 *)temp_s0_2 + 0x40, 0.0f);
            func_003781D0(arg0, temp_s0_2);
            temp_a0 = M2C_FIELD(arg0, void **, 0x14);
            func_0020BD78(temp_a0 + 0x80, 0, M2C_FIELD(temp_a0, f32 *, 0xE0));
        }
    }
}
