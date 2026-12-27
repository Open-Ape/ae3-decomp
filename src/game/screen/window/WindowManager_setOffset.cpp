/* matching device: -fforce-addr. With it the address of each field of a window is calculated by itself, as retail has it. */
#include "game/screen/window.h"

extern "C" {
void Layout_setOffset(Layout *self, f32 x, f32 y);             /* moves all pictures away from their places in the file */
}

static inline bool canMove(s32 kind)
{
    return (kind != WINDOW_TYPE_A) & (kind != WINDOW_TEXT_ONLY) & (kind != WINDOW_PLAIN);
}

/*
 * Only for WINDOW_MESSAGE: 0.1 and 0.4 (0.7 less 0.3) are about the corner of textwindow_l in its file. The next text of the
 * window is placed from the new corner. The offset replaces the one of 0.26 that WindowManager_open has set.
 */
extern "C" void WindowManager_setOffset(WindowManager *self, s32 index, f32 x, f32 y)
{
    if (canMove(self->windows[index].kind)) {
        Layout_setOffset(self->windows[index].frame, x, y);
        self->windows[index].left = x + 0.1f;
        self->windows[index].top = (y + 0.7f) - 0.3f;
    }
}
