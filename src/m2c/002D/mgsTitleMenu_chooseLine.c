#include "common.h"

typedef struct { s128 a, b; } Key;

typedef struct {
    u8 pad0[0x150];
    u8 sub[0x78];
    s32 h1C8;
    u16 h1CC, h1CE;
    u8 pad1D0[4];
    s32 sel;
} Self;

s32 MenuKeys_get(void *, s32);
void Octaword_fromText(Key *, const char *);
void sound_play(Key *);
void screenFade_toBlack(f32);
void mgsTitleMenu_resetAnswers(s32, void *);
extern char menuKeys[];
extern char D_006FD5D8[];
extern char D_006FD5E8[];

/* Lets the player choose a line of the title menu: start, continue, hints, specials or return; return first asks yes
 * or no. */
void mgsTitleMenu_chooseLine(Self *self)
{
    char *pad = menuKeys;
    Key key;
    if (MenuKeys_get(pad, 2) == 2) {
        if (++self->sel == 5)
            self->sel = 0;
        Octaword_fromText(&key, D_006FD5D8);
        sound_play(&key);
    } else if (MenuKeys_get(pad, 2) == 1) {
        if (--self->sel < 0)
            self->sel = 4;
        Octaword_fromText(&key, D_006FD5D8);
        sound_play(&key);
    }
    if (MenuKeys_get(pad, 0) == 5 || MenuKeys_get(pad, 0) == 9) {
        Octaword_fromText(&key, D_006FD5E8);
        sound_play(&key);
        if (self->sel == 0) {
            self->h1CC = 3;
            screenFade_toBlack(1.5f);
            self->h1CE = 17;
        } else if (self->sel == 1) {
            self->h1CE = 6;
            self->h1CC++;
            screenFade_toBlack(0.3f);
        } else if (self->sel == 2) {
            self->h1CE = 9;
            self->h1CC++;
            screenFade_toBlack(0.3f);
        } else if (self->sel == 3) {
            self->h1CE = 12;
            self->h1CC++;
            screenFade_toBlack(0.3f);
        } else if (self->sel == 4) {
            mgsTitleMenu_resetAnswers(self->h1C8, self->sub);
            self->sel = 1;
            self->h1CC = 15;
        }
    }
}
