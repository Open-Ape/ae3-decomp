#include "common.h"
#include "random_range.h"
#include "voice_line.h"

/* Layouts inferred from the accesses below. */
namespace {

struct Handle {
    s16 id, generation;
    Handle() { id = -1; generation = -1; }
};
struct Effect { u16 id, state; };
struct Clock { s32 duration; };
struct Actor;
struct Voice { Actor *actor; };

}

extern "C" {
extern f32 D_00649918;
extern const char D_00711FC0[], D_00711FD8[], D_00711FE8[], D_00711E50[];
extern const char D_00712000[], D_00712018[], D_00712030[], D_00712048[];
void PlayerEffects_playAtJoint(Voice *, Handle *, s32, const char *, f32);
Effect *EffectHandle_playback(Handle *);
Clock *EffectHandle_following(Handle *);
void PlayerEffects_playSound(Voice *, const char *);
void PlayerEffects_say(Voice *, s32);
void PlayerEffects_vibrate(Voice *, s32, f32);
void cameras_shake(f32, f32, f32, f32);
s32 player_getCostume();
s32 PlayerBody_isInAir(Actor *);

/* Chooses effects and sounds for blows, fire, hot water or ice water, shakes the camera and controller, and may play a
 * voice line. */
void PlayerEffects_playHurt(Voice *self, s32 kind, f32 scale)
{
    s32 keep = 1;
    s32 slot = 5;
    f32 size = 1.0f;
    const char *effect = D_00711FC0;
    const char *sound;
    s32 line;
    if (kind == 1) {
        effect = D_00711FD8;
        sound = D_00711FE8;
        line = 29;
    } else if (kind == 2) {
        keep = 0;
        effect = D_00711E50;
        sound = D_00711FE8;
        line = VOICE_LINE(30);
    } else if (kind == 3) {
        effect = D_00712000;
        sound = D_00712018;
        line = VOICE_LINE(31);
    } else {
        slot = 3;
        size = randomRange(1.3f, 1.5f) * scale;
        if (scale >= 1.0f) {
            sound = D_00712048;
            line = player_getCostume() ? 24 : 25;
        } else {
            sound = D_00712030;
            line = PlayerBody_isInAir(self->actor) ? 23 : 24;
        }
    }
    Handle handle;
    PlayerEffects_playAtJoint(self, &handle, slot, effect, size);
    if (!EffectHandle_playback(&handle)->state)
        EffectHandle_playback(&handle)->state = 2;
    if (!keep)
        EffectHandle_following(&handle)->duration = 0;
    PlayerEffects_playSound(self, sound);
    if (D_00649918 > 0.0f)
        PlayerEffects_say(self, line);
    PlayerEffects_vibrate(self, 1, scale);
    cameras_shake(scale * 0.35f, 2.0f, scale * 0.3f, 0.0f);
}
}
