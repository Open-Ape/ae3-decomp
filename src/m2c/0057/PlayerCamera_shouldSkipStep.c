#include "common.h"
#include "game/movies/PlayerCamera.h"

s32 cameras_getCurrent(void);
s32 pauseMenu_isOpen(void);

/* Skips the frame while the pause menu is open, always in mode 2, and in mode 1 only when another camera is current. */
/* matching device: keep both shared exits. */
u8 PlayerCamera_shouldSkipStep(PlayerCamera *self)
{
    s32 state;

    if (pauseMenu_isOpen())
        goto yes;
    state = self->unknown_428;
    if (state == 2)
        goto yes;
    if (state != 1)
        goto no;
    if (cameras_getCurrent() == (s32)self)
        goto no;
yes:
    return 1;
no:
    return 0;
}
