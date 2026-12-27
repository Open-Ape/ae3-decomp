#include "quadword_pair.h"

/* Partial layouts used by the selection update routines. */
typedef struct {
    u8 pad00[0x24];
    s32 value;
    u8 pad28[4];
    s8 increasing;
} Entry;

typedef struct {
    u8 pad00[0x174];
    s32 state;
} Controller;

s32 *CinemaMenu_getItem(s32, void *);
s32 FilmList_isSetUnlocked(s32, s32);
s32 CinemaMenu_isDirectionPressed(Controller *, s32);
s32 sound_play(const QuadwordPair *);
void *MenuKeys_get(s32 *, s32);
extern QuadwordPair D_006CC5B0;
extern QuadwordPair D_006CC5D0;
extern QuadwordPair D_006CC5F0;
extern QuadwordPair D_006CC610;
extern s32 menuKeys;
extern s32 D_006A5AAC;

/* Reads the buttons while Music is selected: moves through the music of the stages and accepts an unlocked one or none. */
void CinemaMenu_updateMusic(Controller *controller)
{
    QuadwordPair key;
    Entry *entry;

    entry = (Entry *)CinemaMenu_getItem((s32)controller, (void *)6);
    if ((s32)MenuKeys_get(&menuKeys, 0) == 5) {
        if (entry->value == 0x14) {
            key = D_006CC5B0;
            sound_play(&key);
            controller->state = 0xE;
        } else if (FilmList_isSetUnlocked(D_006A5AAC, entry->value) != 0) {
            key = D_006CC5D0;
            sound_play(&key);
            controller->state = 0xE;
        }
    } else if (CinemaMenu_isDirectionPressed(controller, 1) != 0) {
        if (entry->value != 0x14) {
            key = D_006CC5F0;
            sound_play(&key);
            entry->increasing = 1;
            entry->value++;
        }
    } else if ((CinemaMenu_isDirectionPressed(controller, 0) != 0) && (entry->value != 0)) {
        key = D_006CC610;
        sound_play(&key);
        entry->increasing = 0;
        entry->value--;
    }
}
