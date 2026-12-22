#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00244788(M2C_UNK **);                  /* extern */
M2C_UNK func_0024B820(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_0024B828(M2C_UNK *);                   /* extern */
extern M2C_UNK **D_00691FD4;
extern M2C_UNK D_006EF480;

void func_00290724(void) {
    func_0024B820(&D_006EF480, 0x80000080);
    func_00244788(D_00691FD4);
    func_0024B828(&D_006EF480);
}
