/* matching device: -fno-optimize-sibling-calls preserves the retail instruction order. */
#include "common.h"
#include "m2c_macros.h"
void func_0038D9CC();
void func_0038DAC8();
void func_0038DBF8(void **, f32, u8);
void func_0038EBB8(void **, f32, f32);
void func_0038EFC8(void **, f32);
void func_0038F5D4(void **, s32, f32);
M2C_UNK func_00535F80();
void func_00536344();
void func_005363A0();
M2C_UNK func_00536760();
extern M2C_UNK D_00692560;
extern void *D_006925A4;
extern void ***D_006925A8;
extern void ***D_006925AC;
extern s32 D_006925B0;
extern s32 D_006925B4;

void func_0029CA0C(void) {
    f32 temp_f1;
    void ***temp_s0;
    void ***temp_s0_2;
    void *temp_s1;

    u8 *state = (u8 *)&D_00692560;
    if (state[4] == 0) {
        func_0038DBF8(M2C_FIELD(D_006925A4, void ***, 0), 1.0f, 0);
        state[4] = 1U;
    }
    temp_s1 = D_006925A4;
    func_0038D9CC(M2C_FIELD(temp_s1, void ***, 0), 8);
    func_0038EFC8(M2C_FIELD(temp_s1, void ***, 0), M2C_FIELD(temp_s1, f32 *, 8));
    temp_f1 = M2C_FIELD(D_006925A4, f32 *, 8);
    if (M2C_FIELD(D_006925A4, f32 *, 4) <= temp_f1) {
        M2C_FIELD(D_006925A4, f32 *, 8) = 0.0f;
    } else {
        M2C_FIELD(D_006925A4, f32 *, 8) = (f32) (temp_f1 + 1.0f);
    }
    temp_s0 = D_006925A8;
    func_0038D9CC(*temp_s0, 8);
    func_0038EBB8(*temp_s0, 0.0f, 0.0f);
    func_00535F80(D_006925A8);
    temp_s0_2 = D_006925AC;
    func_0038D9CC(M2C_FIELD(temp_s0_2, void ***, 0), 8);
    func_0038EFC8(M2C_FIELD(temp_s0_2, void ***, 0), M2C_FIELD(temp_s0_2, f32 *, 0x18));
    func_0038F5D4(M2C_FIELD(temp_s0_2, void ***, 0), M2C_FIELD(temp_s0_2, s32 *, 4), (f32) M2C_FIELD(temp_s0_2, s32 *, 0x14));
    if (M2C_FIELD(temp_s0_2, u8 *, 0x10) == 0) {
        func_0038DAC8(M2C_FIELD(temp_s0_2, void ***, 0), M2C_FIELD(temp_s0_2, s32 *, 0xC), 0xC);
    }
    func_0038D9CC(M2C_FIELD(temp_s0_2, void ***, 0x20), 8);
    func_0038EFC8(M2C_FIELD(temp_s0_2, void ***, 0x20), M2C_FIELD(temp_s0_2, f32 *, 0x24));
    func_00536344(D_006925AC);
    func_005363A0(D_006925B0);
    func_00536760(D_006925B4);
}
