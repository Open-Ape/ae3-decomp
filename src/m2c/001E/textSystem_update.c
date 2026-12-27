#include "common.h"
#include "m2c_macros.h"

M2C_UNK FontCache_beforeFrame(void **);
M2C_UNK fonts_beforeFrame();
M2C_UNK FontTest_update(s32);
extern s32 D_0063F920;
extern u8 D_0063F924;
extern s32 D_0063F928;
extern void **D_0063F930;

#ifdef VERSION_SCPS_15096
/* One step of the text system at the start of each frame, if it is set up. */
void textSystem_update(void) {
    textSystem_readRubyFlag();
    FontCache_beforeFrame(D_0063F930);
    fonts_beforeFrame();
    TextSystem_beforeFrame(D_0063F920);
    FontTest_update(D_0063F928);
}
#else
/* One step of the text system at the start of each frame, if it is set up. */
void textSystem_update(void) {
    if (D_0063F924 != 0) {
        textSystem_readRubyFlag();
        FontCache_beforeFrame(D_0063F930);
        fonts_beforeFrame();
        TextSystem_beforeFrame(D_0063F920);
        FontTest_update(D_0063F928);
    }
}
#endif
