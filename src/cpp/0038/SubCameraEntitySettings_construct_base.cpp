// SubCameraEntitySettings_construct_base and SubCameraEntitySettings_construct: constructor (base-object and complete-object copies) that clears two tables of
// four 32-byte entries.
#include "common.h"

struct Pair {
    u128 a, b;
    Pair() {}
};

struct SubCameraEntitySettings {
    s32 f00;
    s32 f04;
    u8 pad08[0x68];
    Pair f70[4];
    Pair fF0[4];
    SubCameraEntitySettings();
};

SubCameraEntitySettings::SubCameraEntitySettings() : f00(0), f04(0)
{
    for (s32 i = 0; i < 4; i++) {
        f70[i].a = 0;
        f70[i].b = 0;
    }
    Pair zero;
    zero.b = 0;
    zero.a = 0;
    for (s32 i = 0; i < 4; i++) {
        fF0[i].a = 0;
        fF0[i].b = 0;
    }
}
