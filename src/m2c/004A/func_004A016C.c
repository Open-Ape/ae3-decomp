#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001015D0();                   /* extern */
M2C_UNK func_00626C68();                   /* extern */
M2C_UNK func_00626C70();                      /* extern */
M2C_UNK func_00626D48();                 /* extern */

void func_004A016C(void *arg0) {
    u8 sp[0x10];
    M2C_UNK *temp_s1;
    M2C_UNK *temp_t6;
    void *temp_t7;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    func_00626D48(*temp_s1 - 0xC, sp);
    func_00626C70(sp);
    func_00626C68(temp_s1);
    func_001015D0(M2C_FIELD(arg0, M2C_UNK **, 0xC));
    temp_t7 = M2C_FIELD(arg0, void **, 0x14);
    temp_t6 = M2C_FIELD(temp_t7, M2C_UNK **, 4);
    M2C_FIELD(arg0, M2C_UNK **, 8) = temp_t6;
    M2C_FIELD(arg0, void **, 0x14) = (void *) (temp_t7 + 4);
    M2C_FIELD(arg0, M2C_UNK **, 0xC) = temp_t6;
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = (M2C_UNK *) ((u8 *)temp_t6 + 0x200);
}
