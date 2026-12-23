#include "common.h"
#include "m2c_macros.h"

void *_Znwj(M2C_UNK);
void *func_0020BC3C(void *, s32, f32);
void **func_0032161C();
int func_003216BC();
void Octaword_fromText();
void EntityState_construct_base();
void func_003781D0();
f32 func_00381D58(f32);
extern M2C_UNK WaitingForComeInState_vtable;
extern M2C_UNK D_0071AE90;

void WaitingForGetOut_onUpdate(void *arg0) {
    /* matching device: align the local Name buffer. */
    u8 sp[0x20] __attribute__((aligned(16)));
    f32 temp_f20;
    s32 *temp_t5;
    s32 var_t4;
    void **temp_v0;
    void *temp_s0;
    void *temp_t6;

    if (M2C_FIELD(arg0, s32 *, 0x40) >= 0xA) {
        temp_t6 = M2C_FIELD(arg0, void **, 0x14);
        var_t4 = 0;
        if (M2C_FIELD(temp_t6, u8 *, 0xF70) != 0) {
            temp_t5 = M2C_FIELD(temp_t6, s32 **, 0x10B8);
            /* matching device: retain the start pointer before loading the end. */
            while (0) {}
            if (((s32) ((s32)M2C_FIELD(temp_t6, s32 *, 0x10BC) - (s32)temp_t5) >> 2) != 0) {
                var_t4 = *temp_t5 == 0x63;
            }
        }
        if (var_t4 == 0) {
            temp_v0 = func_0032161C();
            M2C_FIELD(*temp_v0, void (**)(void **), 0x18)(temp_v0);
            temp_f20 = func_00381D58(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), f32 *, 0xF38));
            func_0020BC3C((void *)func_003216BC(), 0, temp_f20);
            temp_s0 = _Znwj(0x50);
            Octaword_fromText(sp, &D_0071AE90);
            EntityState_construct_base(temp_s0, sp);
            M2C_FIELD(temp_s0, s32 *, 0x40) = 0;
            M2C_FIELD(temp_s0, M2C_UNK **, 0) = &WaitingForComeInState_vtable;
            func_003781D0(arg0, temp_s0);
        }
    }
}
