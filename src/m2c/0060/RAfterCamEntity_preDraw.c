#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
void func_0020B498();
void func_0020B8F0();
int func_003216BC();
void Timer_advance(void *, f32);
s128 func_0044C3C8(s128, f32);
extern M2C_UNK D_006B6CD8;

void RAfterCamEntity_preDraw(void *arg0) {
    /* matching device: align the local storage for quadword accesses. */
    u8 sp[0x20] __attribute__((aligned(16)));
    void *temp_v0;
    void *var_s0;
    void *var_s1;
    void *var_s2;

    var_s2 = arg0;
    if (M2C_FIELD(arg0, u8 *, 0xF8) == 0) {
        var_s1 = (void *)func_003216BC();
        temp_v0 = _Znwj(0xA0);
        var_s0 = temp_v0;
        M2C_FIELD(sp, s128 *, 0) = M2C_FIELD(var_s2, s128 *, 0x60);
        M2C_FIELD(sp, s128 *, 16) = M2C_FIELD(var_s2, s128 *, 0x70);
        func_0020B498(temp_v0, sp);
        M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006B6CD8;
        M2C_FIELD(var_s2, void **, 0xFC) = var_s0;
        M2C_FIELD(var_s0, s128 *, 0x30) = func_0044C3C8(M2C_FIELD(var_s1, s128 *, 0x30), 1.0f);
        var_s0 = M2C_FIELD(var_s2, void **, 0xFC);
        M2C_FIELD(var_s0, s128 *, 0x40) = func_0044C3C8(M2C_FIELD(var_s1, s128 *, 0x40), 1.0f);
        func_0020B8F0(M2C_FIELD(var_s2, void **, 0xFC));
        M2C_FIELD(var_s2, u8 *, 0xF8) = 1U;
    }
    Timer_advance(var_s2 + 0xF0, 1.0f);
}
