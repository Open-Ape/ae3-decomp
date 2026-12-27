#include "common.h"
#include "m2c_macros.h"

M2C_UNK fonts_afterFrame();
M2C_UNK FontTest_draw(s32);
s32 screen_isPictureDropped();
extern s32 D_0063F920;
extern s32 D_0063F928;
extern void **D_0063F930;

/* Has textSystem_create set up the text system? The Japanese version has no flag for it. */
#ifdef VERSION_SCPS_15096
#define TEXT_READY 1
#else
extern u8 D_0063F924;
#define TEXT_READY (D_0063F924 != 0)
#endif

/* Draws all texts of a frame on top of the scene, unless this picture is dropped to save time. */
void textSystem_draw(void) {
    if (TEXT_READY && (screen_isPictureDropped() == 0)) {
        textSystem_selectFontTexture();
        TextSystem_afterFrame(D_0063F920);
        fonts_afterFrame();
        FontTest_draw(D_0063F928);
        FontCache_afterFrame(D_0063F930);
    }
}
