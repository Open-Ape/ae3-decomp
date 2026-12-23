#include "common.h"
#include "m2c_macros.h"

f32 func_002ABCB4(s32);
void func_0038D9CC(void *, s32);
void func_0038DBF8(s32, f32, u8);
void func_0038EBB8(void *, f32, f32);
void func_0038F10C(void *, f32);
void func_0038F560(void *, f32);
M2C_UNK func_0038F5D4(s32, s32, f32);
void func_0038F6A8(void *, s32, f32, f32, f32, f32);
void func_0038F858(void *, f32, f32, f32);
M2C_UNK func_0038F8EC(s32, s32, f32, f32, f32);
extern s32 D_006A3318;

void func_002B14AC(void *arg0) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0);
    if (temp_t7 != NULL) {
        func_0038D9CC(temp_t7, 0xC);
        func_0038F10C(M2C_FIELD(arg0, void **, 0), M2C_FIELD(arg0, f32 *, 4) * M2C_FIELD(arg0, f32 *, 8));
        func_0038F560(M2C_FIELD(arg0, void **, 0), M2C_FIELD(arg0, f32 *, 4) * M2C_FIELD(arg0, f32 *, 8));
        func_0038F858(M2C_FIELD(arg0, void **, 0), M2C_FIELD(arg0, f32 *, 4) * M2C_FIELD(arg0, f32 *, 8), 1.0f, 1.0f);
        func_0038F5D4((s32) M2C_FIELD(arg0, void **, 0), M2C_FIELD(arg0, s32 *, 0x14), (f32) (s32) (M2C_FIELD(arg0, f32 *, 4) * M2C_FIELD(arg0, f32 *, 8)));
        func_0038F6A8(M2C_FIELD(arg0, void **, 0), M2C_FIELD(arg0, s32 *, 0x14), 0.0f, 1.0f, 0.0f, 0.0f);
        func_0038F8EC((s32) M2C_FIELD(arg0, void **, 0), M2C_FIELD(arg0, s32 *, 0x14), M2C_FIELD(arg0, f32 *, 0x1C), 1.0f, 1.0f);
        func_0038EBB8(M2C_FIELD(arg0, void **, 0), (1.0f - M2C_FIELD(arg0, f32 *, 0xC)) * 0.38f, M2C_FIELD(arg0, f32 *, 0x10));
        func_0038DBF8((s32) M2C_FIELD(arg0, void **, 0), func_002ABCB4(D_006A3318), 0);
        M2C_FIELD(arg0, s8 *, 0x20) = 0;
    }
}
