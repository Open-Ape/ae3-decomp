#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0026CDE0(f32);
void Octaword_fromText(void *, void *);
s32 func_00362178(void *);
extern s32 D_006499AC;
extern M2C_UNK D_006F0DB8;

void func_0029A258(void *arg0) {
    u8 sp[32];
    s32 temp_t6;

    temp_t6 = M2C_FIELD(arg0, s32 *, 8);
    D_006499AC = temp_t6;
    M2C_FIELD(arg0, s32 *, 0xC) = temp_t6;
    Octaword_fromText(sp, &D_006F0DB8);
    func_00362178(sp);
    func_0026CDE0(0.5f);
    M2C_FIELD(arg0, s32 *, 0x164) = 0x1E;
}
