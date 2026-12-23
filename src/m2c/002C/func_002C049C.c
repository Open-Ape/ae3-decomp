#include "common.h"
#include "m2c_macros.h"

void func_002EB344(void *);
void Octaword_fromText(void *, void *);
extern M2C_UNK D_006F9990;

void func_002C049C(s32 arg0, void *arg1) {
    u8 sp[32];
    M2C_FIELD(arg1, f32 *, 0x20) = 0.2f;
    Octaword_fromText(sp, &D_006F9990);
    func_002EB344(sp);
}
