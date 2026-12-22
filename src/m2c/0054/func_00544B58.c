#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EAB00();                     /* extern */
M2C_UNK func_00255718();                   /* extern */
void func_0026CD6C(f32);
M2C_UNK func_0026F0A0();                            /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
M2C_UNK func_00288498();   /* extern */
s32 func_002C5CB0();                             /* extern */
void *func_002C5D4C();                                /* extern */
M2C_UNK func_0036EDFC();                   /* extern */
extern M2C_UNK D_006F9840;
extern M2C_UNK D_006F9850;

void func_00544B58(void *arg0) {
    s32 temp_v0;
    void *var_s0;

    var_s0 = arg0;
    func_001EAB00(2);
    func_0036EDFC(&D_006F9840);
    func_00255718(&D_006F9850);
    func_0026CD6C(0.0f);
    func_0026F0A0();
    func_00288498(0x1B, 0x20, 0x40);
    temp_v0 = func_002C5D4C();
    M2C_FIELD(var_s0, s32 *, 8) = temp_v0;
    M2C_FIELD(var_s0, s32 *, 0xC) = func_002C5CB0(temp_v0);
}
