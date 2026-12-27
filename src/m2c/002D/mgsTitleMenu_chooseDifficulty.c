#include "common.h"

typedef struct { s128 a, b; } Key;

typedef struct {
    u8 pad0[0x1CC];
    u16 h1CC, h1CE;
    int pad;
    s32 sel;
} Self;

extern s32 D_00693A54;
void mgsPlayStatus_confirmDifficultyCurrent(void);
void *MenuKeys_get(void *, s32);
void Octaword_fromText(Key *, const char *);
s32 sound_play(Key *);
void screenFade_toBlack(f32);
extern char menuKeys[];
extern char D_006FD5D8[];
extern char D_006FD600[];
extern char D_006FD5E8[];

/* Lets the player choose normal or hard, stores the choice and starts a new game; cancel leads back to the menu lines. */
void mgsTitleMenu_chooseDifficulty(Self *self)
{
    char *pad = menuKeys;
    Key key;
    if ((s32)MenuKeys_get(pad, 0) == 4) {
        if (++self->sel >= 2)
            self->sel = 1;
        Octaword_fromText(&key, D_006FD5D8);
        sound_play(&key);
    } else if ((s32)MenuKeys_get(pad, 0) == 3) {
        s32 t = self->sel - 1;
        self->sel = t < 0 ? 0 : t;
        Octaword_fromText(&key, D_006FD5D8);
        sound_play(&key);
    }
    if ((s32)MenuKeys_get(pad, 0) == 6) {
        self->sel = 1;
        self->h1CC = 2;
        Octaword_fromText(&key, D_006FD600);
        sound_play(&key);
    } else if ((s32)MenuKeys_get(pad, 0) == 5) {
        self->h1CC = 3;
        screenFade_toBlack(1.5f);
        self->h1CE = 17;
        Octaword_fromText(&key, D_006FD5E8);
        sound_play(&key);
        D_00693A54 = self->sel;
        mgsPlayStatus_confirmDifficultyCurrent();
    }
}
