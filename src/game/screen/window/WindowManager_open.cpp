/* matching device: -fforce-addr. With it the address of each field of a window is calculated by itself, as retail has it. */
#include "game/screen/window.h"

/* Finds a layout in any archive and file by its name. The object has no members. */
struct LayoutFinder {};

extern "C" {
extern LayoutFinder *boss_cutinLoader;    /* made by whoever needs it first */
const LayoutFile *LayoutFinder_find(LayoutFinder *self, const char *name, const char *path, const char *file);
void Layout_setFile(Layout *self, const LayoutFile *file);   /* makes the tracks and the slots of the pictures */
void Layout_createSprites(Layout *self, s32 layer);                /* makes the pictures in a layer of sprites */
void Layout_setFlags(Layout *self, s32 flags);                /* sets bits of all pictures (PictureFlag) */
void Layout_clearFlags(Layout *self, s32 flags);                /* clears bits of all pictures */
void Layout_setOffset(Layout *self, f32 x, f32 y);             /* moves all pictures away from their places in the file */
}

/* The one object that finds layouts by name in a directory; it is made at the first call. */
static inline LayoutFinder *getLayoutFinder()
{
    if (!boss_cutinLoader)
        boss_cutinLoader = new LayoutFinder;
    return boss_cutinLoader;
}

/*
 * The frame is shown from now on, until WindowManager_close. Callers that fade it in set its opacity to 0 right after this.
 * If all windows are open, the index is -1 and memory in front of the first one is overwritten.
 */
extern "C" s32 WindowManager_open(WindowManager *self, s32 kind, s32 layer)
{
    s32 index = WindowManager_findFree(self);

    self->windows[index].kind = kind;
    if (kind != WINDOW_TEXT_ONLY)
        self->windows[index].frame = new Layout;
    else
        self->windows[index].frame = 0;

    switch (self->windows[index].kind) {
    case WINDOW_PLAIN: {
        Layout *frame = self->windows[index].frame;
        Layout_setFile(frame, WindowManager_findLayout(self, "ui_window"));
        Layout_createSprites(frame, layer);
        break;
    }
    case WINDOW_TYPE_A: {
        Layout *frame = self->windows[index].frame;
        Layout_setFile(frame, WindowManager_findLayout(self, "wnd_type_a"));
        Layout_createSprites(frame, layer);
        break;
    }
    case WINDOW_TYPE_C: {
        Layout *frame = self->windows[index].frame;
        Layout_setFile(frame, WindowManager_findLayout(self, "wnd_type_c"));
        Layout_createSprites(frame, layer);
        break;
    }
    case WINDOW_MESSAGE: {
        Layout *frame = self->windows[index].frame;
        Layout_setFile(frame, LayoutFinder_find(getLayoutFinder(), "textwindow_l", "/cinema/static", "ui"));
        Layout_createSprites(frame, layer);
        Layout_setOffset(self->windows[index].frame, 0, 0.26f);
        self->windows[index].left = 0.1f;
        self->windows[index].right = 1.0f;
        self->windows[index].top = 0.7f;
        self->windows[index].bottom = 1.0f;
        break;
    }
    case WINDOW_TEXT_ONLY:
        self->windows[index].isOpen = true;
        return index;
    }
    Layout_setFlags(self->windows[index].frame, PICTURE_SHOWN);
    Layout_clearFlags(self->windows[index].frame, PICTURE_SHOWN_ONCE);
    self->windows[index].isOpen = true;
    return index;
}
