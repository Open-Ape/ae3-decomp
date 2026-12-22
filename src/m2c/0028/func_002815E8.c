#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800();                    /* extern */

void func_0027EBD0(void *, void *, void *, void *);
void func_002815E8(void *arg0, void *arg1, void *arg2, void *arg3) {
    void *p = func_0041B800(0x80);
    func_0027EBD0(p, arg1, arg2, arg3);
    func_0027EEBC(M2C_FIELD(arg0, void **, 0x50), p);
}
