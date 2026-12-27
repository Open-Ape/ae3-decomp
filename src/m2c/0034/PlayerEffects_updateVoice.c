#include "common.h"
#include "voice_line.h"

typedef struct {
    u8 pad[0x1C];
    s32 remaining, line;
    f32 volume, interval, timer;
} SoundState;
typedef struct { const char *name; s32 field4; } SoundEntry;
typedef struct { u128 a, b; } Name;

extern f32 game_pictureTime;
extern SoundEntry D_00697240[];
extern s32 D_006975AC;
int player_getCharacter(void);
void Octaword_fromText(Name *, const char *);
s32 sound_play(const Name *);
void sound_setVolume(s32, s32);

/* Runs once per update: lets the lock of the last voice line run out and plays the repeats of a line with echo. */
void PlayerEffects_updateVoice(SoundState *state)
{
    /* matching device: keep the Name temporary at offset 0x20 in the frame. */
    Name names[2];
    if (D_006975AC > 0)
        D_006975AC--;
    if (state->remaining > 0) {
        state->timer -= game_pictureTime;
        if (state->timer <= 0.0f) {
            Name *name = &names[1];
            Octaword_fromText(name, D_00697240[player_getCharacter() * VOICE_LINES + state->line].name);
            sound_setVolume(sound_play(name), (s32)(state->volume * 127.0f));
            state->remaining--;
            state->volume *= 0.5f;
            state->timer = state->interval;
        }
    }
}
