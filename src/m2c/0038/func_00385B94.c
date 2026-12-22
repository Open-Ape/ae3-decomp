#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EE420();                         /* extern */
M2C_UNK func_001EE590();                         /* extern */
M2C_UNK func_001F0268();                   /* extern */
M2C_UNK func_002A7AF8();                      /* extern */
M2C_UNK func_002A8B74();                      /* extern */
M2C_UNK *func_003704E8();                        /* extern */
s32 func_0037052C();                             /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
extern s32 D_006A2E98;
extern s32 D_006B7120;
extern M2C_UNK D_006B7158;
extern M2C_UNK D_006B7178;

static inline void func_00385B94_member(void *m) {
    func_001EE590(m);
    M2C_FIELD(m, void **, 0) = &D_006B7158;
    func_001EE420(m);
}

void func_00385B94(void *arg0) {
    void *s0;

    M2C_FIELD(arg0, void **, 0) = &D_006B7120;
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0xA0)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0xA0)));
    }
    s0 = M2C_FIELD(arg0, void **, 0xE0);
    if (s0 != NULL) {
        func_002A7AF8(s0);
        func_0041A3B0(s0);
        M2C_FIELD(arg0, void **, 0xE0) = NULL;
    }
    func_00385B94_member((u8 *)arg0 + 0x110);
    M2C_FIELD(arg0, void **, 0xFC) = &D_006B7178;
    func_002A8B74((u8 *)arg0 + 0x58);
    M2C_FIELD(arg0, void **, 0) = &D_006A2E98;
}
