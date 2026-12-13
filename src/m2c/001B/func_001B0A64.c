#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018B5E8(void *, M2C_UNK);                /* extern */
extern M2C_UNK D_006AC938;
extern s8 D_007350D0;
extern M2C_UNK *D_007350D8;

void func_001B0A64(void *arg0) {
    if (D_007350D0 == 0) {
        D_007350D0 = 1;
        D_007350D8 = &D_006AC938;
    }
    M2C_FIELD(arg0, f32 *, 0x640) = 0.1f;
    M2C_FIELD(arg0, s32 *, 0x644) = 1;
    M2C_FIELD(arg0, f32 *, 0x63C) = 0.1f;
    M2C_FIELD(arg0, M2C_UNK ***, 0x650) = &D_007350D8;
    func_0018B5E8(arg0 + 0x654, 3);
}
