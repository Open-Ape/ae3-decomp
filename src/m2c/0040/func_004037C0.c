#include "common.h"
#include "m2c_macros.h"

s32 func_00403808(s32);                             /* extern */
extern M2C_UNK D_00727B80;

void func_004037C0(s32 arg0) {
    func_004030E8();
    if (func_00403808(arg0) == 0) {
        func_004037A0(&D_00727B80);
    }
}
