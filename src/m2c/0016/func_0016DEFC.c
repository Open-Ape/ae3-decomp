#include "common.h"
#include "m2c_macros.h"

void func_001662E0(void *, s32);
void Octaword_fromText(void *, void *);
M2C_UNK func_0049C930(void *, void *, void *, f32, f32, f32, f32);
void *_Znwj(u32);
extern M2C_UNK D_006CE110;
extern M2C_UNK D_006CE118;
extern M2C_UNK D_006CE120;

void func_0016DEFC(void *arg0, void *arg1) {
    u8 workspace[0x60] __attribute__((aligned(16)));
    void *temp_s1;
    void *temp_s1_2;
    void *temp_s1_3;

    temp_s1 = _Znwj(0xA40);
    Octaword_fromText(workspace, &D_006CE110);
    func_0049C930(temp_s1, workspace, arg0, -100.0f, 100.0f, 0.01f, 0.0f);
    func_001662E0(arg1, (s32) temp_s1);
    temp_s1_2 = _Znwj(0xA40);
    Octaword_fromText(workspace + 0x20, &D_006CE118);
    func_0049C930(temp_s1_2, workspace + 0x20, arg0 + 0x60, -10.0f, 10.0f, 0.001f, 0.0f);
    func_001662E0(arg1, (s32) temp_s1_2);
    temp_s1_3 = _Znwj(0xA40);
    Octaword_fromText(workspace + 0x40, &D_006CE120);
    func_0049C930(temp_s1_3, workspace + 0x40, arg0 + 0xC0, 0.0f, 100.0f, 0.1f, 1.0f);
    func_001662E0(arg1, (s32) temp_s1_3);
}
