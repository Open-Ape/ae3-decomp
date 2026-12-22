#include "common.h"
#include "m2c_macros.h"

s32 func_0041CBF8();                                /* extern */
M2C_UNK fflush(s32);                         /* extern */
s32 *func_0041CC20(s32 *arg0);                      /* static */
extern M2C_UNK (*D_0069E690)();
extern M2C_UNK (*D_0069E694)();

void func_0041C890(s32 *arg0) {
    if (func_0041CBF8() == 0) {
        return;
    }
    fflush(*arg0);
    func_0041CC20(arg0);
}
