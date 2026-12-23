#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_0020B498();
void func_0020B8F0();
void func_0028572C();
int func_003216BC();
void *func_00359E74();
void EntityStateMachine_preDraw();
void func_00441F40();
s128 func_0044C3C8(s128, f32);
extern M2C_UNK D_006B57C0;

void MagnetCameraEntity_preDraw(void *arg0) {
    u8 sp[0xA0] __attribute__((aligned(16)));
    M2C_UNK **temp_s0;
    M2C_UNK **temp_v0;
    s128 temp_s0_2;
    void *temp_s1;
    void *temp_v0_2;

    if (M2C_FIELD(arg0, _Bool *, 0x1DC) == 0) {
        M2C_FIELD(arg0, u8 *, 0x1DC) = 1U;
        temp_s1 = (void *)func_003216BC();
        temp_v0 = _Znwj(0xA0);
        M2C_FIELD(sp, s128 *, 0) = M2C_FIELD(arg0, s128 *, 0x80);
        M2C_FIELD(sp, s128 *, 0x10) = M2C_FIELD(arg0, s128 *, 0x90);
        func_0020B498(temp_v0, sp);
        M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B57C0;
        M2C_FIELD(arg0, M2C_UNK ***, 0x1D8) = temp_v0;
        M2C_FIELD(temp_v0, s128 *, 0x30) = func_0044C3C8(M2C_FIELD(temp_s1, s128 *, 0x30), 1.0f);
        temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x1D8);
        M2C_FIELD(temp_s0, s128 *, 0x40) = func_0044C3C8(M2C_FIELD(temp_s1, s128 *, 0x40), 1.0f);
        func_0020B8F0(M2C_FIELD(arg0, M2C_UNK ***, 0x1D8));
    }
    M2C_FIELD(arg0, _Bool *, 0x1D0) = 0;
    EntityStateMachine_preDraw(M2C_FIELD(arg0, s32 *, 0x1E0));
    temp_s0_2 = M2C_FIELD(arg0, s128 *, 0x170);
    func_00441F40((sp + 0x60));
    temp_v0_2 = func_00359E74((sp + 0x60), temp_s0_2);
    M2C_FIELD(sp, s128 *, 0x20) = M2C_FIELD(temp_v0_2, s128 *, 0);
    M2C_FIELD(sp, s128 *, 0x30) = M2C_FIELD(temp_v0_2, s128 *, 0x10);
    M2C_FIELD(sp, s128 *, 0x40) = M2C_FIELD(temp_v0_2, s128 *, 0x20);
    M2C_FIELD(sp, s128 *, 0x50) = M2C_FIELD(temp_v0_2, s128 *, 0x30);
    func_0028572C(1, M2C_FIELD(arg0, s128 *, 0x160), (sp + 0x20), M2C_FIELD(arg0, s128 *, 0x180), arg0, 0x64);
}
