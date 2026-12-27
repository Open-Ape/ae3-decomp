#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void Octaword_fromText(Name *, const char *);
void SoundEffectManager_play(s32, Name *);

extern const char D_007153A0[];
extern s32 D_00697D4C;

/* Plays a sound with the nonsense name hogegero at every tenth count after 20; nothing calls it. */
void SoundTester_playHogegero(s32 n)
{
    if (n > 20 && n % 10 == 1) {
        Name name;
        Octaword_fromText(&name, D_007153A0);
        SoundEffectManager_play(D_00697D4C, &name);
    }
}
