#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_0015958C())(M2C_UNK);              /* extern */
s32 func_0015D8D4();                   /* static */
s32 (***func_0015DCDC(u32 arg0, s32 arg1))(M2C_UNK); /* static */
extern M2C_UNK (***D_00635530)(M2C_UNK);

typedef struct {
    s32 *begin;
    s32 *end;
    s32 pad8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Unk15D94C;

s32 func_0015D94C(void *arg0, s32 arg1) {
    Unk15D94C *p;
    s32 n;

    s32 ret = 0;

    if (func_0015D8D4(arg0) != 0) {
        p = M2C_FIELD(arg0, Unk15D94C **, 0x48);
        if (arg1 < p->end - p->begin) {
            n = p->unkC;
            if (arg1 >= n) {
                p->unk14 = n - 1;
                p->unk10 = arg1 - n + 1;
            } else {
                p->unk14 = arg1;
                p->unk10 = 0;
            }
            ret = 1;
        }
    }
    return ret;
}
