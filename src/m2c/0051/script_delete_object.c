#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0028022C();
s32 func_00281870();
void *func_00281994();
void Octaword_fromText(void *, s32);
s32 func_003E5C70();

s32 script_delete_object(s32 arg0) {
    u8 sp[0x20];
    void *temp_s1;
    s32 t;

    temp_s1 = func_00281994(func_00281870());
    t = func_003E5C70(arg0, 1);
    Octaword_fromText(sp, t);
    func_0028022C(temp_s1, sp);
    return 0;
}
