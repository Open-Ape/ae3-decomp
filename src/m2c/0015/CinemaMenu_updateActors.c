#include "common.h"

/* Two menu pages share a selection and a 32-byte key for each command. */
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

Entry *CinemaMenu_getItem(Controller *, s32);
s32 CinemaMenu_isDirectionPressed(Controller *, s32);
s32 sound_play(const Key *);
s32 MenuKeys_get(void *, s32);
typedef struct {
    u8 pad[0x64];
    s16 entries[4];
} Table;

s32 FilmList_getCurrentFilm(void *);
extern void *D_006A5AAC;
extern Key D_006CC0C0;
extern Key D_006CC0E0;
extern Key D_006CC100;
extern Key D_006CC120;
extern Key D_006CC140;
extern Key D_006CC160;
extern Key D_006CC180;
extern Key D_006CC1A0;
extern Key D_006CC1C0;
extern Key D_006CC1E0;
extern Key D_006CC200;
extern Key D_006CC220;
extern char menuKeys[];
extern s32 D_00731224;
extern s32 D_00731228;

/* Reads the buttons while Monkey Actors is selected: first chooses one of four places, then what to do with the monkey
 * in it. */
void CinemaMenu_updateActors(Controller *self)
{
    char *pad = menuKeys;
    Key key;
    Entry *entry = CinemaMenu_getItem(self, 2);
    if (self->page == 0) {
        if (MenuKeys_get(pad, 0) == 5) {
            void *source = D_006A5AAC;
            self->page = 1;
            Table *table = (Table *)FilmList_getCurrentFilm(source);
            if (table->entries[entry->value] == -1)
                D_00731224 = 0;
            else
                D_00731224 = 1;
            key = D_006CC0C0;
            sound_play(&key);
        } else if (CinemaMenu_isDirectionPressed(self, 1) != 0) {
            if (entry->value != 3) {
                key = D_006CC0E0;
                sound_play(&key);
                entry->increasing = 1;
                entry->value++;
            }
        } else if (CinemaMenu_isDirectionPressed(self, 0) != 0 && entry->value != 0) {
            key = D_006CC100;
            sound_play(&key);
            entry->increasing = 0;
            entry->value--;
        }
    } else {
        if (MenuKeys_get(pad, 0) == 5) {
            Table *table = (Table *)FilmList_getCurrentFilm(D_006A5AAC);
            switch (D_00731224) {
            case 0:
                if (table->entries[entry->value] == -1) {
                    self->state = 8;
                    key = D_006CC120;
                    sound_play(&key);
                } else {
                    key = D_006CC140;
                    sound_play(&key);
                }
                break;
            case 1:
                if (table->entries[entry->value] != -1) {
                    self->state = 7;
                    key = D_006CC160;
                    sound_play(&key);
                } else {
                    key = D_006CC180;
                    sound_play(&key);
                }
                break;
            case 2:
                if (table->entries[entry->value] != -1) {
                    self->state = 9;
                    key = D_006CC1A0;
                    sound_play(&key);
                } else {
                    key = D_006CC1C0;
                    sound_play(&key);
                }
                break;
            }
        } else if (MenuKeys_get(pad, 0) == 6) {
            key = D_006CC1E0;
            sound_play(&key);
            self->page = 0;
        } else if (CinemaMenu_isDirectionPressed(self, 1) != 0) {
            if (D_00731224 != 2) {
                key = D_006CC200;
                sound_play(&key);
                D_00731228 = 1;
                D_00731224++;
            }
        } else if (CinemaMenu_isDirectionPressed(self, 0) != 0 && D_00731224 != 0) {
            key = D_006CC220;
            sound_play(&key);
            D_00731228 = 0;
            D_00731224--;
        }
    }
}
