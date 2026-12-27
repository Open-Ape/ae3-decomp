#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;
extern u8 menuKeys[];
extern const char D_006FC8E8[], D_006FCA10[], D_006FCA20[];
void *MenuKeys_get(void *, s32);
Name Octaword_fromText(const char *);
s32 sound_play(const Name *);

/* Reads the keys while a question is open; returns 0 for yes, 1 for no and -1 while the player has not decided. */
s32 mgsSaveScreen_chooseAnswer(void *self)
{
    Name key;
    void *pad = menuKeys;
    void *menu = self + 0x580;

    if ((s32)MenuKeys_get(pad, 0) == 4) {
        key = Octaword_fromText(D_006FCA10);
        sound_play(&key);
        M2C_FIELD(self, s32 *, 0x60C) = 1;
    } else if ((s32)MenuKeys_get(pad, 0) == 3) {
        key = Octaword_fromText(D_006FCA10);
        sound_play(&key);
        M2C_FIELD(self, s32 *, 0x60C) = 0;
    } else if ((s32)MenuKeys_get(pad, 0) == 5) {
        if (M2C_FIELD(self, s32 *, 0x60C) == 0)
            key = Octaword_fromText(D_006FC8E8);
        else
            key = Octaword_fromText(D_006FCA20);
        sound_play(&key);
        return M2C_FIELD(menu, s32 *, 0x8C);
    } else if ((s32)MenuKeys_get(pad, 0) == 6) {
        key = Octaword_fromText(D_006FCA20);
        sound_play(&key);
        return 1;
    }
    return -1;
}
