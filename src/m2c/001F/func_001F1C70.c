#include "common.h"
#include "m2c_macros.h"

void func_001E1CD8(void *);
void func_001E1D84(void *);
void func_0038D2DC(void *, s32);
M2C_UNK func_0038D4FC(s32);
void func_0038D9CC(void *, s32);
void func_0038EBB8(void *, f32, f32);
void func_0038F10C(void *, f32);
void func_0038F3CC(void *, f32);
void func_0038F560(void *, f32);
void func_0038F858(void *, f32, f32, f32);
void **_Znwj(M2C_UNK);                              /* extern */
M2C_UNK func_001E1E6C(void *);                      /* extern */
M2C_UNK func_001E8884(M2C_UNK *, void *);           /* extern */
M2C_UNK func_0038D610(void **, M2C_UNK);            /* extern */
s32 func_0038FCC4(void **, M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
extern u8 D_006465A1;
extern s32 D_006465C4;
extern void **D_006465C8;
extern f32 D_006465CC;
extern void **D_006A3320;
extern M2C_UNK D_006DC5D8;
extern M2C_UNK D_006DC5E0;
extern M2C_UNK D_006DC5E8;
extern M2C_UNK D_006DC5F8;

void func_001F1C70(void) {
    u8 sp[16];
    f32 temp_f0;
    f32 temp_f1;
    void **temp_v0;

    switch (D_006465C4) {                           /* irregular */
    case 0:
        if (D_006465A1 != 0) {
            D_006465C4 = 1;
            func_001E1D84(sp);
            func_001E8884(&D_006DC5D8, sp);
            func_001E1CD8(sp);
            func_001E1E6C(sp);
        }
        break;
    case 2:
        temp_f0 = D_006465CC + 1.0f;
        temp_f1 = M2C_FIELD(*D_006465C8, f32 *, 8);
        D_006465CC = temp_f0;
        if (temp_f1 <= temp_f0) {
            D_006465CC = temp_f0 - temp_f1;
        }
        func_0038F10C(D_006465C8, D_006465CC);
        func_0038F560(D_006465C8, D_006465CC);
        func_0038F858(D_006465C8, D_006465CC, 1.0f, 1.0f);
        func_0038F3CC(D_006465C8, D_006465CC);
        func_0038EBB8(D_006465C8, -0.3f, -0.3f);
        break;
    case 1:
        temp_v0 = _Znwj(0x1C);
        M2C_FIELD(temp_v0, void **, 0) = NULL;
        M2C_FIELD(temp_v0, s32 *, 8) = 0;
        M2C_FIELD(temp_v0, s32 *, 4) = 0;
        M2C_FIELD(temp_v0, s32 *, 0xC) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x10) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x14) = 0;
        D_006465C8 = temp_v0;
        if (D_006A3320 == NULL) {
            D_006A3320 = _Znwj(1);
        }
        func_0038D2DC(temp_v0, func_0038FCC4(D_006A3320, &D_006DC5F8, &D_006DC5E0, &D_006DC5E8));
        func_0038D610(temp_v0, 8);
        func_0038D9CC(D_006465C8, 4);
        D_006465C4 = 2;
        D_006465CC = 0.0f;
        break;
    }
    if (D_006465C4 != 0) {
        if (D_006465A1 == 0) {
            if (D_006465C8 != NULL) {
                func_0038D4FC((s32) D_006465C8);
                D_006465C8 = NULL;
            }
            D_006465C4 = 1;
        }
    }
}
