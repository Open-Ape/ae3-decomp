#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036C308();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_00572DD0();           /* extern */
M2C_UNK func_00572DF4();           /* extern */
M2C_UNK func_00572E18();           /* extern */
M2C_UNK func_00572E28();                    /* extern */
M2C_UNK func_00572E48();                    /* extern */
M2C_UNK func_00572E68();                    /* extern */
extern M2C_UNK D_006B1558;

void func_00572F30(M2C_UNK **arg0) {
    s32 temp_t6;
    s32 temp_t7;
    s32 temp_t7_2;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1558;
    func_00572E18(M2C_FIELD(arg0, s32 *, 0x48), M2C_FIELD(arg0, s32 *, 0x4C), 0);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x48);
    func_00572E68(temp_t7, ((s32) (M2C_FIELD(arg0, s32 *, 0x50) - temp_t7) >> 4) * 0xAAAAAAAB);
    func_00572DF4(M2C_FIELD(arg0, s32 *, 0x3C), M2C_FIELD(arg0, s32 *, 0x40), 0);
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x3C);
    func_00572E48(temp_t6, ((s32) (M2C_FIELD(arg0, s32 *, 0x44) - temp_t6) >> 4) * 0xCCCCCCCD);
    func_00572DD0(M2C_FIELD(arg0, s32 *, 0x30), M2C_FIELD(arg0, s32 *, 0x34), 0);
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 0x30);
    func_00572E28(temp_t7_2, ((s32) (M2C_FIELD(arg0, s32 *, 0x38) - temp_t7_2) >> 4) * 0xAAAAAAAB);
    func_0036C308(arg0);
    func_0041A3B0(arg0);
}
