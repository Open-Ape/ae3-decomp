#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0017C88C(void *, M2C_UNK);             /* extern */
M2C_UNK func_00180668(void *);                      /* extern */
M2C_UNK func_001818A8(s32);                         /* extern */
M2C_UNK func_00181AE4(s32);                         /* extern */
M2C_UNK func_00181B28(s32);                         /* extern */
M2C_UNK func_00182D50(s32, M2C_UNK);                /* extern */
M2C_UNK func_0018887C(void *);                      /* extern */
M2C_UNK func_0018953C(void *, M2C_UNK);             /* extern */
M2C_UNK func_00189A2C(void *, M2C_UNK);             /* extern */
M2C_UNK func_0018B5E8(void *, M2C_UNK);             /* extern */
M2C_UNK func_00198EE8(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_001A1368(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_001A2B90();                            /* extern */
M2C_UNK func_0020B3F4(void *, s32);                 /* extern */
M2C_UNK func_00275C90(void *);                      /* extern */
s32 func_00276380(s32, M2C_UNK *, M2C_UNK);         /* extern */
M2C_UNK func_00276F68(s32, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_002771C4(s32, void *, M2C_UNK *, void *); /* extern */
s32 func_00277C40(void *, const void *);                  /* extern */
M2C_UNK func_002782D0(s32);                         /* extern */
M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK func_0036252C(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK func_00441F40(void *);                      /* extern */
extern M2C_UNK D_006A65E8;
extern M2C_UNK D_006AB688;
extern M2C_UNK D_006AB6F8;
extern M2C_UNK D_006AB9B8;
extern M2C_UNK D_006ABF08;
extern M2C_UNK D_006AC338;
extern M2C_UNK D_006AC3F8;
extern M2C_UNK D_006D1E20;
extern M2C_UNK D_00732F80;
extern M2C_UNK D_00733930;
extern M2C_UNK D_00733F50;

void func_0019B2CC(void *arg0) {
    s32 temp_t6;
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 4);
    temp_t6 = M2C_FIELD(temp_t7, s32 *, 0x768);
    if (M2C_FIELD(temp_t7, s32 *, 0x770) != temp_t6) {
        func_0020B3F4(temp_t7 + 0x770, temp_t6);
        func_0018B5E8(M2C_FIELD(arg0, void **, 4) + 0x494, 1);
        func_0017C88C(M2C_FIELD(arg0, void **, 4), 3);
    }
}
