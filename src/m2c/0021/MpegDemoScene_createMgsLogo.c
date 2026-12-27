#include "quadword_pair.h"
#include "m2c_macros.h"

extern QuadwordPair D_006E3500;
M2C_UNK **MpegDemoScene_create(void *, s32, s32);

/* Makes the scene with the film of the Dolby logo, which comes before the title of Mesal Gear Solid. */
M2C_UNK **MpegDemoScene_createMgsLogo(void) {
    QuadwordPair key = D_006E3500;
    return MpegDemoScene_create(&key, 0, 0);
}
