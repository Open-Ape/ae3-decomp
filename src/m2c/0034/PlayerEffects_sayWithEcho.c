#include "common.h"

/* The sound part of the player, as in PlayerEffects_updateVoice, which plays the line. */
typedef struct {
    u8 pad[0x1C];
    s32 remaining, line;
    f32 volume, interval, timer;
} SoundState;

/* Plays a voice line with an echo: count times, each time at half the volume. */
void PlayerEffects_sayWithEcho(SoundState *state, s32 line, s32 count, f32 interval)
{
    state->remaining = count;
    state->interval = interval;
    state->timer = 0.001f;
    state->volume = 1.0f;
    state->line = line;
}
