/*
 * Loads the panel of Specter for the screen before a stage (stage_start.h). A file of its own: only with -fforce-addr the compiler
 * calculates the address of lastFrames and frames anew behind the calls, as in the original.
 */
#include "game/game/stage_start.h"
#include "game/screen/sprite_layer.h"

struct LayoutFinder {};             /* finds a layout by its name; it has no members */

enum { LAYER_PANELS = 15 };

extern "C" {
extern LayoutFinder *boss_cutinLoader;    /* made by whoever needs it first */
extern const char *stageStart_specterLayouts[5];
/* "/etc/norma" and "ui_norma", the constants of stage_start.cpp. matching device: written out here, they would move the numbers of this
 * function away from the end of its constants. */
extern const char stageStart_folderText[], stageStart_fileText[];

const LayoutFile *LayoutFinder_find(LayoutFinder *self, const char *name, const char *archive, const char *file);
void Layout_visitPictures(Layout *self);           /* asks for each picture of the file, without effect */
void Layout_setFile(Layout *self, const LayoutFile *file);   /* makes the pictures */
void Layout_createSprites(Layout *self, s32 layer);
void Layout_clearFlags(Layout *self, s32 flags);                /* clears bits of all pictures (PictureFlag) */
void Layout_setTextureMode(Layout *self, s32 priority);
void Layout_setPriority(Layout *self, s32 blend);                /* probably: how the colors meet those behind (SpriteBlend) */
}

extern "C" void SpecterPanel_construct(SpecterPanel *self) throw()
{
    for (s32 i = 0; i < 5; ++i) {
        Layout *layout = self->layouts[i] = new Layout;
        if (!boss_cutinLoader)
            boss_cutinLoader = new LayoutFinder;
        Layout_setFile(layout, LayoutFinder_find(boss_cutinLoader, stageStart_specterLayouts[i], stageStart_folderText,
                                               stageStart_fileText));
        Layout_createSprites(layout, LAYER_PANELS);
        Layout_clearFlags(self->layouts[i], PICTURE_SHOWN | PICTURE_SHOWN_ONCE);
        Layout_setTextureMode(self->layouts[i], 5);
        Layout_visitPictures(self->layouts[i]);
        self->lastFrames[i] = self->layouts[i]->file->length - 1.0f;
        self->frames[i] = 0.0f;
    }
    Layout_setPriority(self->layouts[4], BLEND_ADD_BY_SCREEN);
    for (s32 i = 0; i < 5; ++i)
        self->frames[i] = 0.0f;
    self->appears = true;
    self->disappears = false;
    self->opacity = 0.001f;
}
