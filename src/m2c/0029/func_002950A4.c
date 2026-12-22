#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268(s32);                         /* extern */
M2C_UNK func_00252C88(s32, s32);                    /* extern */
M2C_UNK func_00252CBC(s32, s32, s32);               /* extern */
void *func_00252CD8(s32, s32, s32);                   /* extern */
s32 func_00252E1C();                                /* extern */
M2C_UNK func_0026E704(M2C_UNK *, s32);              /* extern */
M2C_UNK func_0026E7D8(M2C_UNK *);                   /* extern */
s32 func_0026E8D4(M2C_UNK *, M2C_UNK);              /* extern */
s32 func_0028A31C();                                /* extern */
M2C_UNK func_0028A820(s32, M2C_UNK *, s32);         /* extern */
M2C_UNK func_002A81D4(s32, M2C_UNK);                /* extern */
M2C_UNK func_002A8930(void *, u8);                  /* extern */
void *func_002A8FFC(void *, M2C_UNK *);             /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32);                             /* extern */
extern M2C_UNK D_006AFF80;
extern M2C_UNK D_006AFFC8;
extern M2C_UNK D_006F0A88;
extern M2C_UNK D_006F0AC0;
extern M2C_UNK D_006F0B30;
extern M2C_UNK D_006F0BB8;
extern M2C_UNK D_006F0BE0;

void func_002950A4(void *arg0) {
    u8 sp[0x10];
    s32 temp_s0;
    s32 temp_t7;
    s32 temp_t7_2;
    s32 temp_v0_5;
    void *temp_s2;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AFF80;
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x140)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x140)));
    }
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x144)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x144)));
    }
    temp_s2 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), void **, 0x114);
    if (temp_s2 != NULL) {
        temp_v0 = func_002A8FFC(temp_s2, &D_006F0AC0);
        if (temp_v0 != NULL) {
            func_002A8930(temp_v0, 0U);
            M2C_FIELD(temp_v0, s32 *, 0x30) = 0;
        }
        temp_v0_2 = func_002A8FFC(temp_s2, &D_006F0BB8);
        if (temp_v0_2 != NULL) {
            M2C_FIELD(temp_v0_2, s32 *, 0x30) = 0;
        }
        temp_v0_3 = func_002A8FFC(temp_s2, &D_006F0B30);
        if (temp_v0_3 != NULL) {
            M2C_FIELD(temp_v0_3, s32 *, 0x30) = 0;
        }
        temp_v0_4 = func_002A8FFC(temp_s2, &D_006F0A88);
        if (temp_v0_4 != NULL) {
            func_002A8930(temp_v0_4, 0U);
        }
        func_002A81D4(M2C_FIELD(temp_s2, s32 *, 4), 1);
    }
    temp_v0_5 = func_00252E1C();
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x14C);
    if (temp_t7 >= 0) {
        func_00252CBC(temp_v0_5, M2C_FIELD(arg0, s32 *, 0x148), M2C_FIELD(arg0, s32 *, 0x158) + temp_t7);
    }
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 0x150);
    if ((temp_t7_2 >= 0) && (func_00252CD8(temp_v0_5, M2C_FIELD(arg0, s32 *, 0x148), M2C_FIELD(arg0, s32 *, 0x158) + temp_t7_2) != 0)) {
        func_0026E704(sp, func_00252CD8(temp_v0_5, M2C_FIELD(arg0, s32 *, 0x148), M2C_FIELD(arg0, s32 *, 0x158) + M2C_FIELD(arg0, s32 *, 0x150)));
        temp_s0 = func_0028A31C();
        func_0028A820(temp_s0, &D_006F0BE0, func_0026E8D4(sp, 0));
        func_00252CBC(temp_v0_5, M2C_FIELD(arg0, s32 *, 0x148), M2C_FIELD(arg0, s32 *, 0x158) + M2C_FIELD(arg0, s32 *, 0x150));
        func_0026E7D8(sp);
    }
    func_00252C88(temp_v0_5, M2C_FIELD(arg0, s32 *, 0x148));
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AFFC8;
}
