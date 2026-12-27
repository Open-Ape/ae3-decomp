/* matching device: -fforce-addr. With it the address of each field of a window is calculated by itself, as retail has it. */
#include "game/screen/window.h"

extern "C" {
void _ZdlPv(void *);
void Layout_clear(Layout *self);                           /* deletes the pictures, as the destructor does */
void Layout_clearFlags(Layout *self, s32 flags);                /* clears bits of all pictures */
s32 SHandle_isAlive(s32 handle);      /* whether there is still an object */
void *SHandle_h2p(s32 handle);    /* the object */
void CTask_kill(void *object);   /* removes it and what it contains */
}

/* The handle of the text stays in the window, but its object is gone. */
extern "C" void WindowManager_close(WindowManager *self, s32 index)
{
    if ((self->windows + index)->isOpen) {
        if ((u8)SHandle_isAlive((self->windows + index)->text))
            CTask_kill(SHandle_h2p((self->windows + index)->text));

        if (self->windows[index].kind != WINDOW_TEXT_ONLY) {
            Layout_clearFlags(self->windows[index].frame, PICTURE_LINKED | PICTURE_SHOWN | PICTURE_SHOWN_ONCE);
            Layout_clear(self->windows[index].frame);
            Layout *frame = self->windows[index].frame;
            if (frame) {
                Layout_clear(frame);
                _ZdlPv(frame);
            }
        }
        self->windows[index].frame = 0;
        self->windows[index].isOpen = false;
    }
}
