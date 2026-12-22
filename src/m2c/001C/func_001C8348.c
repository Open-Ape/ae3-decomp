#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001C8164();             /* extern */
s32 func_002BA170();                                /* extern */
M2C_UNK func_002BB03C();                    /* extern */
M2C_UNK func_002BB0A8();                         /* extern */
s32 func_002BB0D0();                                /* extern */
void func_0036D498(void *);                  /* extern */
M2C_UNK **func_0041B800();                   /* extern */
extern M2C_UNK D_006D8960;

void func_001C8348(u8 **arg0, s32 arg1, s32 arg2) {
    u8 *p;
    u8 *q;
    s32 h;
    s32 (***obj)(void *, s32, void *);

    *arg0 = NULL;
    if (arg1 != 0) {
        func_002BB03C(arg1, arg2);
        p = (u8 *)func_0041B800(0x18);
        h = func_002BA170();
        func_0036D498(p + 0x10);
        M2C_FIELD(p, s32 *, 0x14) = h;
        M2C_FIELD(p, u8 ***, 0) = arg0;
        *arg0 = p;
        M2C_FIELD(p, s32 *, 8) = func_002BB0D0();
        q = *arg0;
        obj = M2C_FIELD(q, s32 (****)(void *, s32, void *), 0x14);
        M2C_FIELD(q, s32 *, 4) = (**obj)(obj, M2C_FIELD(q, s32 *, 8) * 0x90, &D_006D8960);
        func_001C8164(*arg0, arg1);
        func_001C80F8(*arg0);
        func_002BB0A8(arg1);
    }
}
