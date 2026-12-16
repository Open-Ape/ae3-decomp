#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_0038ADB4();
M2C_UNK func_0038B048();
/* The caller supplies the fade in f12 for forwarding to func_0038DBF8. */
void func_0038B164(void *, s32, f32);
void func_0038C618(void *, f32, f32);
void func_0038C638();
M2C_UNK func_0038C6B4();
void func_0038D9CC();
void func_0038DC78(void **, s32, s32, f32);
void func_0038F10C(void **, f32);
extern void *D_006A5B08;

void func_0053CF54(void *arg0) {
    f32 temp_f0;
    f32 temp_f1;
    void *temp_s0;
    void *temp_v0;
    void **temp_a0;

    if (M2C_FIELD(arg0, _Bool *, 0x69) == 0) {
        if (D_006A5B08 == 0) {
            temp_v0 = _Znwj(0x1000);
            func_0038ADB4(temp_v0);
            D_006A5B08 = temp_v0;
        }
        temp_s0 = D_006A5B08;
        func_0038D9CC(M2C_FIELD(arg0, void ***, 0x48), 8);
        temp_a0 = M2C_FIELD(arg0, void ***, 0x50);
        if (temp_a0 != NULL) {
            func_0038D9CC(temp_a0, 8);
            func_0038F10C(M2C_FIELD(arg0, void ***, 0x50), (f32) M2C_FIELD(arg0, s32 *, 0x6C));
        }
        if (M2C_FIELD(arg0, s32 *, 0x60) == 0) {
            func_0038DC78(M2C_FIELD(arg0, void ***, 0x48), M2C_FIELD(arg0, s32 *, 0x58), 0, M2C_FIELD(arg0, f32 *, 0x64));
            func_0038DC78(M2C_FIELD(arg0, void ***, 0x48), M2C_FIELD(arg0, s32 *, 0x5C), 0, M2C_FIELD(arg0, f32 *, 0x64) * 0.5f);
        } else {
            func_0038DC78(M2C_FIELD(arg0, void ***, 0x48), M2C_FIELD(arg0, s32 *, 0x58), 0, M2C_FIELD(arg0, f32 *, 0x64) * 0.5f);
            func_0038DC78(M2C_FIELD(arg0, void ***, 0x48), M2C_FIELD(arg0, s32 *, 0x5C), 0, M2C_FIELD(arg0, f32 *, 0x64));
        }
        func_0038C618(M2C_FIELD(arg0, void **, 0x4C), M2C_FIELD(arg0, f32 *, 0x64), 0.0f);
        if (M2C_FIELD(arg0, _Bool *, 0x68) != 0) {
            func_0038B164(temp_s0, M2C_FIELD(arg0, s32 *, 0x54), M2C_FIELD(arg0, f32 *, 0x64));
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x64);
            if (temp_f1 >= 0.91999996f) {
                M2C_FIELD(arg0, f32 *, 0x64) = 1.0f;
            } else {
                M2C_FIELD(arg0, f32 *, 0x64) = temp_f1 + 0.08f;
            }
        } else {
            func_0038B164(temp_s0, M2C_FIELD(arg0, s32 *, 0x54), M2C_FIELD(arg0, f32 *, 0x64));
            temp_f0 = M2C_FIELD(arg0, f32 *, 0x64);
            if (temp_f0 <= 0.08f) {
                M2C_FIELD(arg0, f32 *, 0x64) = 0.0f;
                func_0038B048(temp_s0, M2C_FIELD(arg0, s32 *, 0x54));
                M2C_FIELD(arg0, s32 *, 0x54) = -1;
                M2C_FIELD(arg0, _Bool *, 0x69) = 1U;
            } else {
                M2C_FIELD(arg0, f32 *, 0x64) = temp_f0 - 0.08f;
            }
        }
        func_0038C638(M2C_FIELD(arg0, s32 *, 0x4C));
        func_0038C6B4(M2C_FIELD(arg0, s32 *, 0x4C));
    }
}
