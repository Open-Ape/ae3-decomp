#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_0015958C())(M2C_UNK);              /* extern */
M2C_UNK *func_0041B800();                    /* extern */
s32 (***func_0015DCDC(u32 arg0, s32 arg1))(M2C_UNK); /* static */
extern M2C_UNK (***D_00635530)(M2C_UNK);

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} S_0015A604;

void func_0015A604(S_0015A604 **arg0) {
    S_0015A604 *p;
    u8 unused[16];

    p = (S_0015A604 *)func_0041B800(0xC);
    *arg0 = p;
    p->b = 0;
    p->c = 0;
    p->a = 0;
}
