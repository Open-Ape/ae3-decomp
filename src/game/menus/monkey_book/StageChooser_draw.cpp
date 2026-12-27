/* A part of src/game/menus/monkey_book.cpp that matches only with another option of the compiler (see build.flags). */
#include "game/menus/monkey_book.h"

extern "C" {
extern s32 game_tvSystem;                  /* 0: NTSC, 448 lines; otherwise PAL, 512 lines */
extern s32 pictureHeight;                  /* height of the screen in pixels */
void drawTextureInSize(s32 texture, s32 x, s32 y, s32 width, s32 height, u32 color, s32 depth, s32 pass, s32);
void drawTexture(s32 texture, s32 x, s32 y, s32 color, s32 depth, s32 pass, u8); /* in the size of the texture */

/* matching device: the older code forms the address in every call. */
#ifdef VERSION_SCPS_15096
#define HELP (&self->help)
#else
#define HELP help
#endif

/*
 * Every frame: draws the picture of the stage over the whole screen, then the title, the names and the help. The part "return"
 * is for the step LOOKING, "decide" for the others.
 */
void StageChooser_draw(StageChooser *self)
{
#ifndef VERSION_SCPS_15096
    NamedLayout *help;
    s32 height = pictureHeight;
#endif
    /* matching device: the address of the chooser, moved by whole files. */
    u32 offset = self->current * sizeof(StageMonkeys);
    s32 texture = ((StageChooser *)((u32)self + offset))->files[0].texture;
    if (texture >= 0) {
#ifdef VERSION_SCPS_15096
        drawTexture(texture, 0x7000, 0x7200, self->color, 0, 9, 0);
#else
        if (game_tvSystem == 0) {
            drawTexture(texture, 0x7000, (0x800 - (height / 2)) * 0x10, self->color, 0, 9, 0);
        } else {
            drawTextureInSize(texture, 0x7000, (0x800 - (height / 2)) * 0x10, 0x2000, height * 16, 0x80808080, 0, 9, 0);
        }
#endif
    }
#ifndef VERSION_SCPS_15096
    help = &self->help;
#endif
    if (self->isLooking) {
        NamedLayout_hidePartsLike(HELP, "decide");
        NamedLayout_showPartsLike(HELP, "return");
        NamedLayout_hidePart(HELP, "buttonCircle");
        NamedLayout_hidePart(HELP, "buttonCross");
        NamedLayout_showPart(HELP, "buttonSelect");
    } else {
        NamedLayout_showPartsLike(HELP, "decide");
        NamedLayout_hidePartsLike(HELP, "return");
        NamedLayout_showPart(HELP, "buttonCircle");
        NamedLayout_showPart(HELP, "buttonCross");
        NamedLayout_hidePart(HELP, "buttonSelect");
    }
    NamedLayout *layout = &self->help;
    NamedLayout_draw(&self->title);
    NamedLayout_draw(&self->names);
    NamedLayout_draw(layout);
    NamedLayout_movePart(layout, "returnBase", 0.05f, 0.0f);
    NamedLayout_movePart(layout, "returnName", 0.05f, 0.0f);
    NamedLayout_movePart(layout, "buttonSelect", 0.05f, 0.0f);
}
}
