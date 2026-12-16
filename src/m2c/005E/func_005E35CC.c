#include "common.h"
#include "m2c_macros.h"
void *_Znwj(M2C_UNK);
void func_0035AB88(void *, void *);
void func_00378100(void *, void *);
void func_003781D0(void *, void *);
void func_00379B9C();
void func_0037A6DC(void *, f32);
f32 func_0037A6E4();
void func_0037A738(void *, f32);
extern M2C_UNK D_006B54E0;
extern M2C_UNK D_00718F38;

void func_005E35CC(void *arg0) {
    u8 sp[0xB0] __attribute__((aligned(16)));
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;

    temp_s0 = arg0 + 0x40;
    func_0037A738(temp_s0, 1.0f);
    if ((M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), u8 *, 0xED) == 0) && (func_0037A6E4(temp_s0) > 0.5f)) {
        f32 zero = 0.0f;
        temp_s0_2 = M2C_FIELD(arg0, void **, 0x14);
        M2C_FIELD(sp, s128 *, 0x90) = M2C_FIELD(temp_s0_2, s128 *, 0xA0);
        M2C_FIELD(sp, s128 *, 0xA0) = M2C_FIELD(temp_s0_2, s128 *, 0xB0);
        func_00379B9C((sp + 0x0), (sp + 0x90), 1);
        M2C_FIELD(temp_s0_2, s32 *, 0x1A4) = 0;
        M2C_FIELD(temp_s0_2, s32 *, 0x190) = 0;
        M2C_FIELD(temp_s0_2, _Bool *, 0x198) = 0;
        M2C_FIELD(temp_s0_2, s32 *, 0x194) = 0;
        M2C_FIELD(temp_s0_2, s32 *, 0x19C) = 0;
        M2C_FIELD(temp_s0_2, s128 *, 0x120) = M2C_FIELD(sp, s128 *, 0x0);
        M2C_FIELD(temp_s0_2, s128 *, 0x130) = M2C_FIELD(sp, s128 *, 0x10);
        M2C_FIELD(temp_s0_2, s128 *, 0x140) = M2C_FIELD(sp, s128 *, 0x20);
        M2C_FIELD(temp_s0_2, s128 *, 0x150) = M2C_FIELD(sp, s128 *, 0x30);
        M2C_FIELD(temp_s0_2, s128 *, 0x160) = M2C_FIELD(sp, s128 *, 0x40);
        M2C_FIELD(temp_s0_2, s128 *, 0x170) = M2C_FIELD(sp, s128 *, 0x50);
        M2C_FIELD(temp_s0_2, s128 *, 0x180) = M2C_FIELD(sp, s128 *, 0x60);
        M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x1A0), u8 *, 0x30) = 1;
        temp_s0_3 = _Znwj(0x50);
        func_0035AB88((sp + 0x90), &D_00718F38);
        func_00378100(temp_s0_3, (sp + 0x90));
        M2C_FIELD(temp_s0_3, M2C_UNK **, 0) = &D_006B54E0;
        func_0037A6DC(temp_s0_3 + 0x40, zero);
        func_0037A6DC(temp_s0_3 + 0x48, zero);
        M2C_FIELD(temp_s0_3, _Bool *, 0x44) = 0;
        func_003781D0(arg0, temp_s0_3);
    }
}
