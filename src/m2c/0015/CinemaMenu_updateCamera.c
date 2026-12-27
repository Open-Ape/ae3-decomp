#include "common.h"

typedef struct { s128 a, b; } Key;

typedef struct {
    u8 pad00[0x24];
    s32 value;
    u8 pad28[4];
    s8 increasing;
} Entry;

typedef struct {
    u8 pad00[0x174];
    s32 state;
    u8 pad178[4];
    u8 page;
} Controller;

s32 *CinemaMenu_getItem(Controller *, s32);
s32 CinemaMenu_isDirectionPressed(Controller *, s32);
void sound_play(Key *);
s32 MenuKeys_get(void *, s32);
extern Key D_006CC3B0;
extern Key D_006CC3D0;
extern Key D_006CC3F0;
extern Key D_006CC410;
extern Key D_006CC430;
extern Key D_006CC450;
extern Key D_006CC470;
extern char menuKeys[];
extern s32 D_0073122C;
extern s32 D_00731230;

/* Reads the buttons while Camera is selected: opens the command Start filming and gives it to the menu when the player
 * accepts again. */
void CinemaMenu_updateCamera(Controller *self)
{
    char *pad = menuKeys;
    Key key;
    if (self->page == 0) {
        Entry *entry = (Entry *)CinemaMenu_getItem(self, 4);
        if (MenuKeys_get(pad, 0) == 5) {
            key = D_006CC3B0;
            sound_play(&key);
            self->page = 1;
        } else if (CinemaMenu_isDirectionPressed(self, 1) != 0) {
            if (entry->value != 0) {
                key = D_006CC3D0;
                sound_play(&key);
                entry->increasing = 1;
                entry->value++;
            }
        } else if (CinemaMenu_isDirectionPressed(self, 0) != 0 && entry->value != 0) {
            key = D_006CC3F0;
            sound_play(&key);
            entry->increasing = 0;
            entry->value--;
        }
    } else {
        if (MenuKeys_get(pad, 0) == 5) {
            key = D_006CC410;
            sound_play(&key);
            if (D_0073122C == 0)
                self->state = 11;
            else
                self->state = 12;
        } else if (MenuKeys_get(pad, 0) == 6) {
            key = D_006CC430;
            sound_play(&key);
            self->page = 0;
        } else if (CinemaMenu_isDirectionPressed(self, 1) != 0) {
            if (D_0073122C != 0) {
                key = D_006CC450;
                sound_play(&key);
                D_00731230 = 1;
                D_0073122C++;
            }
        } else if (CinemaMenu_isDirectionPressed(self, 0) != 0 && D_0073122C != 0) {
            key = D_006CC470;
            sound_play(&key);
            D_00731230 = 0;
            D_0073122C--;
        }
    }
}
