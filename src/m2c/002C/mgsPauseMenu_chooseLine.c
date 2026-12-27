#include "common.h"

typedef struct { s128 a, b; } Key;

typedef struct {
    u8 pad0[0x18C];
    u16 h18C, h18E;
    s32 sel;
} Self;

s32 MenuKeys_get(void *, s32);
void Octaword_fromText(Key *, const char *);
void sound_play(Key *);
void screenFade_toBlack(f32);
extern char menuKeys[];
extern char D_006FB9F0[];
extern char D_006FBA00[];
extern char D_006FBA10[];

/* Lets the player move through the four lines of the pause menu: go on playing, listen to hint calls, memory card or
 * quit. */
void mgsPauseMenu_chooseLine(Self *self)
{
    char *pad = menuKeys;
    Key key;
    if (MenuKeys_get(pad, 2) == 2) {
        if (++self->sel == 4)
            self->sel = 0;
        Octaword_fromText(&key, D_006FB9F0);
        sound_play(&key);
    } else if (MenuKeys_get(pad, 2) == 1) {
        if (--self->sel < 0)
            self->sel = 3;
        Octaword_fromText(&key, D_006FB9F0);
        sound_play(&key);
    }
    if (MenuKeys_get(pad, 0) == 5) {
        switch (self->sel) {
        case 0:
            self->h18E = 12;
            self->h18C++;
            Octaword_fromText(&key, D_006FBA00);
            sound_play(&key);
            break;
        case 1:
            self->h18E = 9;
            screenFade_toBlack(0.3f);
            self->h18C++;
            Octaword_fromText(&key, D_006FBA10);
            sound_play(&key);
            break;
        case 2:
            self->h18E = 3;
            screenFade_toBlack(0.3f);
            self->h18C++;
            Octaword_fromText(&key, D_006FBA10);
            sound_play(&key);
            break;
        case 3:
            self->sel = 1;
            self->h18C = 6;
            Octaword_fromText(&key, D_006FBA10);
            sound_play(&key);
            break;
        }
    } else if (MenuKeys_get(pad, 0) == 6) {
        self->h18E = 12;
        self->h18C++;
        Octaword_fromText(&key, D_006FBA00);
        sound_play(&key);
    } else if (MenuKeys_get(pad, 0) == 9) {
        self->h18E = 12;
        self->h18C++;
        Octaword_fromText(&key, D_006FBA00);
        sound_play(&key);
    }
}
