#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK **func_0041B800();                   /* extern */
M2C_UNK func_0044E3DC();          /* extern */
extern u8 D_00630274;
extern M2C_UNK **D_00630278;

void func_0010C538(void) {
    u8 sp[0x10];
    M2C_UNK **temp_v0;

    D_00630274 = 0;
    temp_v0 = func_0041B800(4);
    func_0044E3DC(temp_v0, sp);
    D_00630278 = temp_v0;
}
