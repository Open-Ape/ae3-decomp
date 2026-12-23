#include "common.h"
#include "m2c_macros.h"

s32 func_0025B1E0(void *);
void func_0025B208(void *, s32, s32);
void func_0025B2AC(void *);
void func_0028FA34(s32, s32, f32, f32);
M2C_UNK func_002EB964(s32);
M2C_UNK func_002EC0C0(void *);
void Octaword_fromText(void *, void *);
s32 func_00370660(f32);
M2C_UNK func_002EBF94(void *, M2C_UNK *);
M2C_UNK func_002EC93C(void *, M2C_UNK);
M2C_UNK func_002ECB58(void *, void *, M2C_UNK);
M2C_UNK func_002ED174(void *, M2C_UNK);
extern M2C_UNK D_00694BF0;
extern f32 D_00694C84;
extern M2C_UNK D_00701D18;
extern M2C_UNK D_00701D20;

void func_002EE458(void *arg0, void *arg1) {
    u8 workspace[0x30] __attribute__((aligned(16)));
    s32 temp_v0;
    void *temp_t6;

    temp_v0 = func_0025B1E0(arg1);
    switch (temp_v0) {
    case 0:
        func_002ED174(arg0, 3);
        func_002EBF94(arg0, &D_00694BF0);
        func_002EC93C(arg0, 3);
        if (M2C_FIELD(arg0, u8 *, 0x2D30) != 0) {
            Octaword_fromText(workspace, &D_00701D18);
            func_0028FA34(M2C_FIELD(arg0, s32 *, 0x238), (s32) workspace, 1.0f, 1.0f);
        }
        func_0025B2AC(arg1);
        func_0025B208(arg1, 0x80000000, func_00370660(0.75f));
        break;
    case 2:
        temp_t6 = M2C_FIELD(arg0, void **, 0x250);
        if (D_00694C84 <= (M2C_FIELD(temp_t6, f32 *, 0x100) / M2C_FIELD(arg0, f32 *, 0x254))) {
            M2C_FIELD(temp_t6, s8 *, 0x11D) = 1;
advance:
            func_0025B2AC(arg1);
        }
        break;
    case 1:
        func_002ECB58(workspace + 0x20, arg0, 4);
        func_002ED174(arg0, 0x11);
        if (M2C_FIELD(arg0, u8 *, 0x2D30) != 0) {
            Octaword_fromText(workspace, &D_00701D20);
            func_0028FA34(M2C_FIELD(arg0, s32 *, 0x238), (s32) workspace, 1.0f, 1.0f);
        }
        goto advance;
    }
    func_002EC0C0(arg0);
    func_002EB964((s32) arg0);
}
