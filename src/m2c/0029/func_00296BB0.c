#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268();                         /* extern */
M2C_UNK func_002A83B4();                         /* extern */
M2C_UNK func_002A8930();                /* extern */
s32 func_002A8F60();               /* extern */
s32 func_002A8FFC();               /* extern */
M2C_UNK func_0035AB88();        /* extern */
s32 func_003704E8();                             /* extern */
s32 func_0037052C();                        /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
M2C_UNK func_0052A4E0();                   /* extern */
extern M2C_UNK D_006AFF20;
extern M2C_UNK D_006F0A70;
extern M2C_UNK D_006F0C50;

void func_00296BB0(M2C_UNK *arg0) {
    u8 sp[0x20];
    void *temp_s1;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AFF20;
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x130)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x130)));
    }
    temp_s1 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x60), void **, 0x114);
    if (temp_s1 != NULL) {
        func_0035AB88(sp, M2C_FIELD(arg0, M2C_UNK **, 0x138));
        func_002A8930(func_002A8F60(temp_s1, sp), 0);
        func_002A8930(func_002A8FFC(temp_s1, &D_006F0C50), 0);
        func_002A8930(func_002A8FFC(temp_s1, &D_006F0A70), 0);
        func_002A83B4(M2C_FIELD(temp_s1, s32 *, 4));
    }
    func_0052A4E0(arg0);
    func_0041A3B0(arg0);
}
