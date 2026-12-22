#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800();                   /* extern */
extern M2C_UNK D_006B2770;

void func_0032D8A4(void *, void *);
void func_003245A0(void *, void *, void *);
void *func_003302F4(void *arg0) {
    void *p = func_0041B800(0x40);
    void *q = func_0041B800(0xA0);
    func_0032D8A4(q, arg0);
    func_003245A0(p, arg0, q);
    M2C_FIELD(p, void **, 0) = &D_006B2770;
    M2C_FIELD(p, s32 *, 0x38) = M2C_FIELD(p, s32 *, 0x2C);
    return p;
}
