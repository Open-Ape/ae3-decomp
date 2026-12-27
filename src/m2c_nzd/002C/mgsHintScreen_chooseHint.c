#include "common.h"

typedef struct { s128 a, b; } Key;

typedef struct {
    u8 pad0[0x198];
    u16 h198, h19A;
    s32 top;
    s32 cur;
    u8 pad1A4[8];
    s32 count;
} Self;

s32 MenuKeys_get(void *, s32);
void Octaword_fromText(Key *, const char *);
void sound_play(Key *);
void screenFade_toBlack(f32);
extern char menuKeys[];
extern char D_006F9BA8[];
extern char D_006F9BB8[];
extern char D_006F9BC8[];

/* Lets the player scroll through the hints and choose one; entry 0 leads to the controls page, the others to a radio
 * talk. */
void mgsHintScreen_chooseHint(Self *self)
{
    char *pad = menuKeys;
    Key key;
    if (MenuKeys_get(pad, 2) == 2) {
        if (++self->cur == 6) {
            self->cur = 5;
            if (++self->top == 13)
                self->top = 12;
        }
        Octaword_fromText(&key, D_006F9BA8);
        sound_play(&key);
    } else if (MenuKeys_get(pad, 2) == 1) {
        if (--self->cur < 0) {
            s32 t;
            self->cur = 0;
            t = self->top - 1;
            self->top = t < 0 ? 0 : t;
        }
        Octaword_fromText(&key, D_006F9BA8);
        sound_play(&key);
    }
    if (MenuKeys_get(pad, 0) == 5) {
        s32 i = (self->cur + self->top) % 18;
        Octaword_fromText(&key, D_006F9BB8);
        sound_play(&key);
        if (i == 0) {
            self->h19A = 7;
            self->h198++;
        } else if (i < self->count) {
            self->h19A = 4;
            screenFade_toBlack(0.3f);
            self->h198++;
        }
    } else if (MenuKeys_get(pad, 0) == 6) {
        self->h198++;
        self->h19A = 10;
        screenFade_toBlack(0.3f);
        Octaword_fromText(&key, D_006F9BC8);
        sound_play(&key);
    }
}
