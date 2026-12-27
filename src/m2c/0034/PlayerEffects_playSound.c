#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void Octaword_fromText(Name *, const char *);
s32 sound_play(const Name *);

/* Plays a sound by its name without a place in the stage, so it is equally loud everywhere. */
void PlayerEffects_playSound(void *self, const char *text)
{
    Name name;
    Octaword_fromText(&name, text);
    sound_play(&name);
}
