#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK func_00543B8C();
extern s32 D_006931C8;
extern M2C_UNK D_006F94D8;

void func_002BDF00(s32 arg0, s32 arg1) {
    u8 sp[0x20];
    if (D_006931C8 == 0) {
        Octaword_fromText(sp, &D_006F94D8);
        MGSBikkuriManEntity_create(sp);
    }
    func_00543B8C(D_006931C8, 0, arg0, arg1);
}
