#include "common.h"

typedef struct {
    u8 b0;
    s32 mode;
} Self;

s32 CinemaDebug_isLocked(Self *);
s32 MenuKeys_get(void *, s32);
void *debugMenu_get(void);
s32 DebugMenu_getSelected(void *);
void DebugMenu_close(void *);
void CinemaDebug_openPage(Self *, s32);
extern char menuKeys[];

/* Reads the keys in every picture while the debug menu of the film mode is open, and changes the page or closes it. */
void CinemaDebug_update(Self *self)
{
    char *pad;
    s32 four;
    s32 r;
    if (CinemaDebug_isLocked(self))
        return;
    if (!self->b0)
        return;
    pad = menuKeys;
    four = 4;
    r = MenuKeys_get(pad, 0);
    if (r == 5) {
        switch (self->mode) {
        case 0:
            switch (DebugMenu_getSelected(debugMenu_get())) {
            case 4:
                CinemaDebug_openPage(self, 2);
                break;
            case 2:
                CinemaDebug_openPage(self, 1);
                break;
            case 5:
                DebugMenu_close(debugMenu_get());
                self->b0 = 0;
                break;
            }
            break;
        case 1:
            if (DebugMenu_getSelected(debugMenu_get()) == four)
                CinemaDebug_openPage(self, 0);
            break;
        case 2:
            if (DebugMenu_getSelected(debugMenu_get()) == 30)
                CinemaDebug_openPage(self, 0);
            break;
        }
    } else if (MenuKeys_get(pad, 0) == 6) {
        switch (self->mode) {
        case 0:
            self->b0 = 0;
            break;
        case 1:
        case 2:
            CinemaDebug_openPage(self, 1);
            break;
        }
    }
}
