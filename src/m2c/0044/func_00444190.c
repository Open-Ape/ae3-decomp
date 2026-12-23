#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0010CD14(s32);
s32 func_00444168(s32, s32);

/* The Japanese function is another one: it hands the member at 0x1110 to func_0010CD14. */
#ifdef VERSION_SCPS_15096
void func_00444190(s32 arg0) {
    func_0010CD14(arg0 + 0x1110);
}
#else
s32 func_00444190(s32 arg0, s32 arg1) {
    return func_00444168(arg0 - 0x10, arg1);
}
#endif
