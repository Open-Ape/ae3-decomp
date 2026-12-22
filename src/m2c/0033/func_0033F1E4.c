#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0024B820(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_0024B828(M2C_UNK *);                   /* extern */
M2C_UNK func_00342928(s32);                         /* extern */
M2C_UNK func_00347614();                            /* extern */
M2C_UNK func_00351190(s32);                         /* extern */
extern M2C_UNK D_007110A8;

void func_0033F1E4(void *arg0) {
    func_0024B820(&D_007110A8, 0x80FF5F00);
    func_00342928(M2C_FIELD(arg0, s32 *, 0x40));
    func_00351190(M2C_FIELD(arg0, s32 *, 0x44));
    func_00347614();
    func_0024B828(&D_007110A8);
}
