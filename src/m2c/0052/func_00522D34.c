#include "common.h"
#include "m2c_macros.h"

void func_0028FA34(s32, s32, f32, f32);
void Octaword_fromText(void *, void *);

void func_00522D34(void *arg0) {
    u8 sp[32];
    Octaword_fromText(sp, M2C_FIELD(arg0, void **, 4));
    func_0028FA34(0, (s32) sp, 1.0f, 1.0f);
}
