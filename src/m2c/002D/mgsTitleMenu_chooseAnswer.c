#include "common.h"

typedef struct { s128 a, b; } Key;

typedef struct {
    u8 pad0[0x1CC];
    u16 h1CC, h1CE;
    int pad;
    s32 sel;
} Self;

void *MenuKeys_get(void *, s32);
void Octaword_fromText(Key *, const char *);
s32 sound_play(Key *);
void screenFade_toBlack(f32);
extern char menuKeys[];
extern char D_006FD5D8[];
extern char D_006FD600[];
extern char D_006FD5E8[];

/* Lets the player answer whether to leave the minigame: yes fades out and leaves, no or cancel returns to the menu
 * lines. */
void mgsTitleMenu_chooseAnswer(Self *self)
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

    s32 input = (s32)MenuKeys_get(pad, 0);
    /* matching device: retain the selected mode in s2 across the second input query. */
    register s32 selected asm("s2") = 4;
    if (input == 6)
        goto select;
    if ((s32)MenuKeys_get(pad, 0) == 5) {
        if (self->sel)
            goto select;
        self->h1CC = 3;
        screenFade_toBlack(1.5f);
        Octaword_fromText(&key, D_006FD5E8);
        sound_play(&key);
        self->h1CE = 18;
    }
    return;

select:
    self->sel = selected;
    self->h1CC = 2;
    Octaword_fromText(&key, D_006FD600);
    sound_play(&key);
}
