#include "common.h"
#include "m2c_macros.h"

void *func_0041B800(M2C_UNK);                       /* extern */
s32 func_0041B8B0(M2C_UNK);                         /* extern */
void func_0012FA8C(void *arg0);                     /* static */

void func_0012F9E4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0) = 0;
    M2C_FIELD(arg0, s8 *, 1) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = func_0041B8B0(0x2C00);
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    func_0012FA8C(arg0);
    M2C_FIELD(arg0, void **, 0x10) = func_0041B800(0x100);
}
