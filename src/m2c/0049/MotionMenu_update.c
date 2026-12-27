#include "quadword_pair.h"

/* Partial layout inferred from the two selection modes and the row limit. */
typedef struct {
    u8 pad00[0x30];
    s32 choice;
    u8 pad34[0x20];
    s32 mode;
    s32 page;
    s32 row;
    s32 scroll;
} Selection;

s32 FilmList_isSetUnlocked(s32, s32);
s32 sound_play(const QuadwordPair *);
s32 MenuKeys_get(void *, s32);
s32 MotionMenu_showPage(Selection *, s32);

extern s32 menuKeys;
extern s32 D_006A5AAC;
extern QuadwordPair D_006CA700, D_006CA720, D_006CA740, D_006CA760;
extern QuadwordPair D_006CA780, D_006CA7A0, D_006CA7C0, D_006CA7E0;

/* Moves the selection in the menu by the player's buttons; the seventh page can be reached only after it was unlocked. */
void MotionMenu_update(Selection *self)
{
    QuadwordPair key;
    s32 count;
    s32 *input = &menuKeys;

    if (self->mode == 0) {
        if (MenuKeys_get(input, 0) == 1) {
            if (self->choice != 0) {
                key = D_006CA700;
                sound_play(&key);
            }
            self->choice = 0;
        } else if (MenuKeys_get(input, 0) == 2) {
            if (self->choice != 1) {
                key = D_006CA720;
                sound_play(&key);
            }
            self->choice = 1;
        }
        return;
    }

    /* matching device: reuse the same comparison value in both page controls. */
    s32 one = 1;
    if (MenuKeys_get(input, 4) == 3) {
        if (self->page != one) {
            self->row = 0;
            self->page--;
            self->scroll = 0;
            MotionMenu_showPage(self, self->page);
            key = D_006CA740;
            sound_play(&key);
        }
    } else if (MenuKeys_get(input, 4) == 4) {
        s32 last = FilmList_isSetUnlocked(D_006A5AAC, 20) ? 7 : 6;
        if (last != self->page) {
            self->row = 0;
            self->page++;
            self->scroll = 0;
            MotionMenu_showPage(self, self->page);
            key = D_006CA760;
            sound_play(&key);
        }
    } else if (MenuKeys_get(input, 4) == one) {
        if (self->row == 0) {
            if (self->scroll != 0) {
                self->scroll--;
                MotionMenu_showPage(self, self->page);
                key = D_006CA780;
                sound_play(&key);
            }
        } else {
            self->row--;
            key = D_006CA7A0;
            sound_play(&key);
        }
    } else if (MenuKeys_get(input, 4) == 2) {
        count = 0;
        switch (self->page) {
        case 1: count = 26; break;
        case 2: count = 15; break;
        case 3: count = 7; break;
        case 4: count = 11; break;
        case 5: count = 6; break;
        case 6: count = 18; break;
        case 7: count = 8; break;
        }
        if (self->row >= 5) {
            if (self->scroll + self->row >= count - 1) {
                self->scroll = count - self->row - 1;
            } else {
                self->scroll++;
                MotionMenu_showPage(self, self->page);
                key = D_006CA7C0;
                sound_play(&key);
            }
        } else if (self->row >= count) {
            self->row = count;
        } else {
            self->row++;
            key = D_006CA7E0;
            sound_play(&key);
        }
    }
}
