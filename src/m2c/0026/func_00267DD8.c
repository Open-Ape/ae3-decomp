#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023C3D8();
void Octaword_fromText(void *, const char *);

s32 func_00267DD8(void *arg0, const char *name, s32 arg2) {
    u8 sp[0x20];
    if (arg2 == 0) {
        Octaword_fromText(sp, name);
        func_0023C3D8(M2C_FIELD(arg0, void **, 0xFC), sp);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xFC), s32 *, 0x50) = 1;
    }
    return 1;
}
