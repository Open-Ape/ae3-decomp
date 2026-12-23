#include "common.h"
#include "m2c_macros.h"

void func_0020BD78(M2C_UNK *, M2C_UNK, f32);
M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);

void func_00108990(M2C_UNK *arg0, f32 fparg0) {
    u8 sp[0x20];
    Octaword_fromText(sp, arg0);
    func_0020BD78(sp, 0, fparg0);
}
