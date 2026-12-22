#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001BC2A8();                 /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
void *func_002BA170(void);                              /* extern */
M2C_UNK func_002BB03C();                    /* extern */
M2C_UNK func_002BB0A8();                         /* extern */
s32 func_002BB0D0();                                /* extern */
void func_0036D498(void *);                      /* extern */
s128 *func_0041B800();                       /* extern */
extern M2C_UNK D_006D65D0;

void func_001BC3A8(void **arg0, s32 arg1, s32 arg2) {
    u8 *p;
    u8 *q;
    void *a;
    s32 (***al)(void *, s32, void *);

    *arg0 = NULL;
    if (arg1 != 0) {
        func_002BB03C(arg1, arg2);
        p = (u8 *)func_0041B800(0x18);
        a = func_002BA170();
        func_0036D498(p + 0x10);
        M2C_FIELD(p, void **, 0x14) = a;
        M2C_FIELD(p, void ***, 0) = arg0;
        *arg0 = p;
        M2C_FIELD(p, s32 *, 8) = func_002BB0D0();
        q = *arg0;
        al = M2C_FIELD(q, s32 (****)(void *, s32, void *), 0x14);
        M2C_FIELD(q, s32 *, 4) = (**al)(al, M2C_FIELD(q, s32 *, 8) * 0x50, &D_006D65D0);
        func_001BC2A8(*arg0, arg1);
        func_001BC23C(*arg0);
        func_002BB0A8(arg1);
    }
}
