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

/* Lets the player answer yes or no after the last line of the pause menu; yes fades out and returns to the title of
 * Mesal Gear Solid. */
void mgsPauseMenu_chooseAnswer(Self *self)
{
    char *pad = menuKeys;
    Key key;
    if (MenuKeys_get(pad, 0) == 4) {
        if (++self->sel >= 2)
            self->sel = 1;
        Octaword_fromText(&key, D_006FB9F0);
        sound_play(&key);
    } else if (MenuKeys_get(pad, 0) == 3) {
        s32 t = self->sel - 1;
        self->sel = t < 0 ? 0 : t;
        Octaword_fromText(&key, D_006FB9F0);
        sound_play(&key);
    }
    if (MenuKeys_get(pad, 0) == 5) {
        if (self->sel == 1) {
            self->h18E = 1;
            self->h18C++;
            self->sel = 3;
            Octaword_fromText(&key, D_006FBA00);
            sound_play(&key);
        } else if (self->sel == 0) {
            self->h18C = 2;
            self->h18E = 13;
            screenFade_toBlack(1.5f);
            Octaword_fromText(&key, D_006FBA10);
            sound_play(&key);
        }
    } else if (MenuKeys_get(pad, 0) == 6) {
        self->h18E = 1;
        self->h18C++;
        self->sel = 3;
    } else if (MenuKeys_get(pad, 0) == 9) {
        self->h18E = 12;
        self->h18C = 2;
        Octaword_fromText(&key, D_006FBA00);
        sound_play(&key);
    }
}
