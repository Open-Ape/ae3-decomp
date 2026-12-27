#include "common.h"

typedef struct Body Body;

void PlayerEffects_playSoundAtBodyWithVolume(Body **self, const char *text, f32 alpha);

/* Plays a sound by its name at the place where the player is, at full volume. */
void PlayerEffects_playSoundAtBody(Body **self, const char *text)
{
    PlayerEffects_playSoundAtBodyWithVolume(self, text, 1.0f);
}
