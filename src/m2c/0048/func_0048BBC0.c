#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00104470();    /* extern */
M2C_UNK func_0010EFE0();           /* extern */
M2C_UNK *func_0041B800();  /* extern */
struct Entry *func_0047EB04(s32);                             /* extern */
M2C_UNK func_0048C3BC();                   /* extern */
extern s128 D_006C1FF8;

void func_0048BBC0(M2C_UNK *arg0) {
    s32 var_t6;

    var_t6 = -1;
    if (M2C_FIELD(arg0, u8 *, 0x78) == 0) {
        if (!(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
            var_t6 = M2C_FIELD(arg0, s32 *, 0x60);
        }
    }
    if (var_t6 != 0) {
        return;
    }
    func_0048C3BC(func_0041B800(0x6F0));
    func_0010EFE0(M2C_FIELD(arg0, M2C_UNK **, 0xE0), &D_006C1FF8);
    func_0010EFE0(M2C_FIELD(M2C_FIELD(arg0, void **, 0x1AC), M2C_UNK **, 0xE0), &D_006C1FF8);
    func_0010EFE0(M2C_FIELD(arg0, M2C_UNK **, 0xE0), &D_006C1FF8);
    func_0010EFE0(M2C_FIELD(M2C_FIELD(arg0, void **, 0x1AC), M2C_UNK **, 0xE0), &D_006C1FF8);
    func_00104470(arg0, 1);
}
