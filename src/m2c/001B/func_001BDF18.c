#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001BDD34();                 /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
void *func_002BA170(void);                              /* extern */
M2C_UNK func_002BB03C();                    /* extern */
M2C_UNK func_002BB0A8();                         /* extern */
s32 func_002BB0D0();                                /* extern */
void func_0036D498(void *);                      /* extern */
s128 *func_0041B800();                       /* extern */
extern M2C_UNK D_006D6B48;

void func_001BDF18(void **arg0, s32 arg1, s32 arg2) {
    void **vt;
    void *h;
    u8 *p;
    u8 *q;

    *arg0 = NULL;
    if (arg1 == 0) {
        return;
    }
    func_002BB03C(arg1, arg2);
    p = (u8 *)func_0041B800(0x18);
    h = func_002BA170();
    func_0036D498(p + 0x10);
    M2C_FIELD(p, void **, 0x14) = h;
    M2C_FIELD(p, void ***, 0) = arg0;
    *arg0 = p;
    M2C_FIELD(p, s32 *, 8) = func_002BB0D0();
    q = *arg0;
    vt = M2C_FIELD(q, void **, 0x14);
    M2C_FIELD(q, s32 *, 4) = (*(s32 (**)(void *, s32, void *))*vt)(vt, M2C_FIELD(q, s32 *, 8) * 0x30, &D_006D6B48);
    func_001BDD34(*arg0, arg1);
    func_001BDCC8(*arg0);
    func_002BB0A8(arg1);
}
