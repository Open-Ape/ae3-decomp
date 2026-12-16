#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00255718(M2C_UNK *);                   /* extern */
M2C_UNK func_0026CF50(f32);                         /* extern */
M2C_UNK func_002BEF14(s32);                         /* extern */
void *func_002C5D4C();                                /* extern */
M2C_UNK func_0036EDFC(M2C_UNK *);                   /* extern */
extern M2C_UNK D_006F9550;
extern M2C_UNK D_006F9560;

void func_005441DC(void *arg0) {
    s32 temp_v0;

    func_0036EDFC(&D_006F9550);
    func_00255718(&D_006F9560);
    func_0026CF50(0.1f);
    temp_v0 = func_002C5D4C();
    M2C_FIELD(arg0, s32 *, 8) = temp_v0;
    func_002BEF14(temp_v0);
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
}
