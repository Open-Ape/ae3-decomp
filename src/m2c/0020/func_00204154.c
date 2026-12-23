#include "common.h"
#include "m2c_macros.h"

M2C_UNK EffectPlacerEntity_create();
M2C_UNK func_00168360();
M2C_UNK func_0018A0EC();
s32 func_00203E10();
M2C_UNK func_00203F10();
s32 func_00203F9C();
M2C_UNK func_002077B8();
M2C_UNK func_002077D8();
s32 func_00207F84();
s32 func_0020A0B8();
M2C_UNK func_0020A4C0();
M2C_UNK func_0020B8F0();
s32 func_00236878();
M2C_UNK func_002676D4();
M2C_UNK func_002906FC();
M2C_UNK func_00290724();
M2C_UNK TrapSingleEntity_create();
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
    TrapSingleEntity_create();
    func_0020A4C0();
    if (func_00203F9C() != 0) {
        func_0018A0EC();
    } else {
        func_00203F10();
    }
    EffectPlacerEntity_create();
}
