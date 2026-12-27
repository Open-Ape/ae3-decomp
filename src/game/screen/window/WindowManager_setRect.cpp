/* matching device: -fforce-addr. With it the address of each field of a window is calculated by itself, as retail has it. */
#include "game/screen/window.h"

extern "C" {
void Layout_setRect(Layout *self, f32 left, f32 top, f32 right, f32 bottom);
}

static inline bool canMove(s32 kind)
{
    return (kind != WINDOW_TYPE_A) & (kind != WINDOW_TEXT_ONLY) & (kind != WINDOW_PLAIN);
}

/*
 * A text that the window has already stays where it is: WindowManager_setTextOffset moves it. The questions (YesNoWindowImpl_construct)
 * call this too, but without effect: their windows are of the kinds 0 and 5.
 */
extern "C" void WindowManager_setRect(WindowManager *self, s32 index, f32 left, f32 top, f32 right, f32 bottom)
{
    if (canMove(self->windows[index].kind)) {
        Layout_setRect(self->windows[index].frame, left, top, right, bottom);
        self->windows[index].left = left;
        self->windows[index].top = top;
        self->windows[index].right = right;
        self->windows[index].bottom = bottom;
    }
}
