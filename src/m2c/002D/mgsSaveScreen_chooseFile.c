#include "common.h"

typedef struct { s128 a, b; } Key;

typedef struct {
    u8 pad0[0x560];
    s32 sel;
    u16 state, next;
    s32 mode, flags;
} Self;

void *MenuKeys_get(void *, s32);
void Octaword_fromText(Key *, const char *);
s32 sound_play(Key *);
void screenFade_toBlack(f32);
extern char menuKeys[];
extern char D_006FCA10[];
extern char D_006FCA20[];
extern char D_006FC8E8[];

/* Reads the keys while no question is open: moves the cursor over the five save files, confirms one of them or leaves
 * the screen. */
void mgsSaveScreen_chooseFile(Self *self)
{
    char *pad = menuKeys;
    Key key;
    if ((s32)MenuKeys_get(pad, 2) == 2) {
        if (++self->sel == 5)
            self->sel = 4;
        Octaword_fromText(&key, D_006FCA10);
        sound_play(&key);
    } else if ((s32)MenuKeys_get(pad, 2) == 1) {
        s32 t = self->sel - 1;
        self->sel = t < 0 ? 0 : t;
        Octaword_fromText(&key, D_006FCA10);
        sound_play(&key);
    }
    if ((s32)MenuKeys_get(pad, 0) == 5) {
        Octaword_fromText(&key, D_006FC8E8);
        sound_play(&key);
        self->flags |= 2;
    } else if ((s32)MenuKeys_get(pad, 0) == 6) {
        Octaword_fromText(&key, D_006FCA20);
        sound_play(&key);
        if (self->mode == 2) {
            self->flags |= 0x402;
        } else {
            self->next = 5;
            self->state++;
            screenFade_toBlack(0.3f);
        }
    }
}
