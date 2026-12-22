#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00167FD8();                            /* extern */
M2C_UNK func_00168360();                            /* extern */
M2C_UNK func_0018A0EC();                            /* extern */
s32 func_00203E10();                                /* extern */
M2C_UNK func_00203F10();                            /* extern */
s32 func_00203F9C();                                /* extern */
M2C_UNK func_002077B8();                            /* extern */
M2C_UNK func_002077D8();                         /* extern */
s32 func_00207F84();                                /* extern */
s32 func_0020A0B8();                                /* extern */
M2C_UNK func_0020A4C0();                            /* extern */
M2C_UNK func_0020B8F0();                         /* extern */
s32 func_00236878();                                /* extern */
M2C_UNK func_002676D4();                            /* extern */
M2C_UNK func_002906FC();                            /* extern */
M2C_UNK func_00290724();                            /* extern */
M2C_UNK func_0037D310();                            /* extern */
extern s32 D_00635470;
extern s32 D_00649D60;

void func_00204154(void) {
    func_002906FC();
    func_002676D4();
    func_00290724();
    if (D_00635470 != 2) {
        func_0020B8F0(func_0020A0B8());
    }
    func_00168360();
    if (func_00203E10() != 0) {
        func_00203F10();
        return;
    }
    if (func_00207F84() == 0) {
        func_002077B8();
        if (func_00236878() == 0) {
            func_002077D8(D_00649D60);
        }
    }
    func_0037D310();
    func_0020A4C0();
    if (func_00203F9C() != 0) {
        func_0018A0EC();
    } else {
        func_00203F10();
    }
    func_00167FD8();
}
