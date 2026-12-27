#include "common.h"

typedef struct { s128 a, b; } Key;

typedef struct {
    u8 pad00[0x140];
    s32 count;
    s32 pages[10];
    u8 pad16C[0];
    s32 cur;
    u8 dir;
    u8 pad171[3];
    s32 state;
    u8 pad178[4];
    u8 sub;
} Controller;

typedef struct {
    s32 f0;
    s32 f4;
} Sys;

s32 CinemaDebug_isLocked(void *);
void CinemaDebug_openPage(void *, s32);
void CinemaMenu_updateScreening(Controller *);
void CinemaMenu_updateFile(Controller *);
void CinemaMenu_updateActors(Controller *);
void CinemaMenu_updateSets(Controller *);
void CinemaMenu_updateCamera(Controller *);
void CinemaMenu_updateRename(Controller *);
void CinemaMenu_updateMusic(Controller *);
void CinemaMenu_updateSounds(Controller *);
void CinemaMenu_updateSubtitles(Controller *);
s32 CinemaMenu_updateReturn(Controller *);
s32 CinemaMenu_isDirectionPressed(Controller *, s32);
s32 sound_play(Key *);
void *MenuKeys_get(void *, s32);
extern Key D_006CBE20;
extern Key D_006CBE40;
extern char menuKeys[];
/* matching device: keep the controller pointer reloads conditional. */
extern __attribute__((weak)) u8 *D_006A5AB4;
/* matching device: preserve the separate input samples. */
extern volatile Sys pads_states;

static inline s32 PadDown(volatile Sys *p, s32 mask)
{
    return p->f4 & mask;
}

/* Reads the buttons for one frame: runs the selected list or moves to the next icon, and returns the chosen command, 0
 * if there is none. */
s32 CinemaMenu_update(Controller *self)
{
    Key key;
    if (CinemaDebug_isLocked(D_006A5AB4) == 0) {
        if (pads_states.f4 & 2) {
            CinemaDebug_openPage(D_006A5AB4, 0);
            return 0;
        }
        else if (*D_006A5AB4 != 0)
            return 0;
    }
    if (self->sub != 0) {
        u8 *e = (u8 *)self + self->cur * 4;
        switch (*(s32 *)(e + 0x144)) {
        case 2:
            CinemaMenu_updateActors(self);
            break;
        case 4:
            CinemaMenu_updateCamera(self);
            break;
        case 0:
        case 1:
        case 3:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            break;
        }
    } else {
        s32 r = 0;
        char *pad;
        u8 *e = (u8 *)self + self->cur * 4;
        switch (*(s32 *)(e + 0x144)) {
        case 0:
            CinemaMenu_updateScreening(self);
            break;
        case 1:
            CinemaMenu_updateFile(self);
            break;
        case 2:
            CinemaMenu_updateActors(self);
            break;
        case 3:
            CinemaMenu_updateSets(self);
            break;
        case 4:
            CinemaMenu_updateCamera(self);
            break;
        case 5:
            CinemaMenu_updateRename(self);
            break;
        case 6:
            CinemaMenu_updateMusic(self);
            break;
        case 7:
            CinemaMenu_updateSounds(self);
            break;
        case 8:
            CinemaMenu_updateSubtitles(self);
            break;
        case 9:
            r = CinemaMenu_updateReturn(self);
            break;
        }
        if (r != 0)
            return self->state;
        pad = menuKeys;
        if ((s32)MenuKeys_get(pad, 0) == 5)
            return self->state;
        if ((s32)MenuKeys_get(pad, 0) == 6)
            return self->state;
        if (CinemaMenu_isDirectionPressed(self, 2) != 0) {
            if (self->cur != 0) {
                key = D_006CBE20;
                sound_play(&key);
                self->dir = 0;
                self->cur--;
            }
        } else if (CinemaMenu_isDirectionPressed(self, 3) != 0) {
            if (self->count - 1 != self->cur) {
                key = D_006CBE40;
                sound_play(&key);
                self->dir = 1;
                self->cur++;
            }
        }
    }
    return self->state;
}
