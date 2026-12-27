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

Entry *CinemaMenu_getItem(Controller *, s16);
s32 FilmList_isSetUnlocked(s32, s32);
s32 CinemaMenu_isDirectionPressed(Controller *, s32);
s32 sound_play(const QuadwordPair *);
s32 MenuKeys_get(s32 *, s32);
extern QuadwordPair D_006CBF00;
extern QuadwordPair D_006CBF20;
extern QuadwordPair D_006CBF40;
extern QuadwordPair D_006CBFA0;
extern QuadwordPair D_006CBFC0;
extern QuadwordPair D_006CBFE0;
extern QuadwordPair D_006CC2B0;
extern QuadwordPair D_006CC2D0;
extern QuadwordPair D_006CC2F0;
extern QuadwordPair D_006CC4D0;
extern QuadwordPair D_006CC4F0;
extern QuadwordPair D_006CC510;
extern QuadwordPair D_006CC670;
extern QuadwordPair D_006CC690;
extern QuadwordPair D_006CC6B0;
extern QuadwordPair D_006CC710;
extern QuadwordPair D_006CC730;
extern QuadwordPair D_006CC750;
extern s32 menuKeys;
extern s32 D_006A5AAC;

/* Reads the buttons while Screening is selected; the accept button starts the playback of the film. */
void CinemaMenu_updateScreening(Controller *controller)
{
    QuadwordPair key;
    Entry *entry;

    entry = CinemaMenu_getItem(controller, 0);
    if (MenuKeys_get(&menuKeys, 0) == 5) {
        key = D_006CBF00;
        sound_play(&key);
        controller->state = 3;
    } else if (CinemaMenu_isDirectionPressed(controller, 1) != 0) {
        if (entry->value != 0) {
            key = D_006CBF20;
            sound_play(&key);
            entry->increasing = 1;
            entry->value++;
        }
    } else if ((CinemaMenu_isDirectionPressed(controller, 0) != 0) && (entry->value != 0)) {
        key = D_006CBF40;
        sound_play(&key);
        entry->increasing = 0;
        entry->value--;
    }
}

/* Reads the buttons while File is selected: moves between Rename and Save and gives the command of the chosen row. */
void CinemaMenu_updateFile(Controller *controller)
{
    QuadwordPair key;
    s32 input;
    s32 value;
    Entry *entry;

    entry = CinemaMenu_getItem(controller, 1);
    input = MenuKeys_get(&menuKeys, 0);
    if (input == 5) {
        value = entry->value;
        if (value == 0) {
            controller->state = input;
        } else if (value == 1) {
            controller->state = 4;
        }
        key = D_006CBFA0;
        sound_play(&key);
    } else if (CinemaMenu_isDirectionPressed(controller, 1) != 0) {
        if (entry->value != 1) {
            key = D_006CBFC0;
            sound_play(&key);
            entry->increasing = 1;
            entry->value++;
        }
    } else if ((CinemaMenu_isDirectionPressed(controller, 0) != 0) && (entry->value != 0)) {
        key = D_006CBFE0;
        sound_play(&key);
        entry->increasing = 0;
        entry->value--;
    }
}

/* Reads the buttons while Movie Set is selected: moves through the 21 stages and accepts only a set that the player
 * has unlocked. */
void CinemaMenu_updateSets(Controller *controller)
{
    QuadwordPair key;
    Entry *entry;

    entry = CinemaMenu_getItem(controller, 3);
    if (MenuKeys_get(&menuKeys, 0) == 5) {
        if (FilmList_isSetUnlocked(D_006A5AAC, entry->value) != 0) {
            key = D_006CC2B0;
            sound_play(&key);
            controller->state = 0xA;
        }
    } else if (CinemaMenu_isDirectionPressed(controller, 1) != 0) {
        if (entry->value != 0x14) {
            key = D_006CC2D0;
            sound_play(&key);
            entry->increasing = 1;
            entry->value++;
        }
    } else if ((CinemaMenu_isDirectionPressed(controller, 0) != 0) && (entry->value != 0)) {
        key = D_006CC2F0;
        sound_play(&key);
        entry->increasing = 0;
        entry->value--;
    }
}

/* Reads the buttons while the item Rename is selected; probably never runs, because no unlock level puts this item
 * into the menu. */
void CinemaMenu_updateRename(Controller *controller)
{
    QuadwordPair key;
    Entry *entry;

    entry = CinemaMenu_getItem(controller, 5);
    if (MenuKeys_get(&menuKeys, 0) == 5) {
        key = D_006CC4D0;
        sound_play(&key);
        controller->state = 0xD;
    } else if (CinemaMenu_isDirectionPressed(controller, 1) != 0) {
        if (entry->value != 0) {
            key = D_006CC4F0;
            sound_play(&key);
            entry->increasing = 1;
            entry->value++;
        }
    } else if ((CinemaMenu_isDirectionPressed(controller, 0) != 0) && (entry->value != 0)) {
        key = D_006CC510;
        sound_play(&key);
        entry->increasing = 0;
        entry->value--;
    }
}

/* Reads the buttons while Sound effects is selected; the accept button opens the screen for the sounds of the film. */
void CinemaMenu_updateSounds(Controller *controller)
{
    QuadwordPair key;
    Entry *entry;

    entry = CinemaMenu_getItem(controller, 7);
    if (MenuKeys_get(&menuKeys, 0) == 5) {
        key = D_006CC670;
        sound_play(&key);
        controller->state = 0xF;
    } else if (CinemaMenu_isDirectionPressed(controller, 1) != 0) {
        if (entry->value != 0) {
            key = D_006CC690;
            sound_play(&key);
            entry->increasing = 1;
            entry->value++;
        }
    } else if ((CinemaMenu_isDirectionPressed(controller, 0) != 0) && (entry->value != 0)) {
        key = D_006CC6B0;
        sound_play(&key);
        entry->increasing = 0;
        entry->value--;
    }
}

/* Reads the buttons while Subtitles is selected; the accept button opens the screen for the subtitles of the film. */
void CinemaMenu_updateSubtitles(Controller *controller)
{
    QuadwordPair key;
    Entry *entry;

    entry = CinemaMenu_getItem(controller, 8);
    if (MenuKeys_get(&menuKeys, 0) == 5) {
        key = D_006CC710;
        sound_play(&key);
        controller->state = 0x10;
    } else if (CinemaMenu_isDirectionPressed(controller, 1) != 0) {
        if (entry->value != 0) {
            key = D_006CC730;
            sound_play(&key);
            entry->increasing = 1;
            entry->value++;
        }
    } else if ((CinemaMenu_isDirectionPressed(controller, 0) != 0) && (entry->value != 0)) {
        key = D_006CC750;
        sound_play(&key);
        entry->increasing = 0;
        entry->value--;
    }
}
