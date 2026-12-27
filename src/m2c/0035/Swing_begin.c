#include "common.h"

/* Vector, timer and sound fields inferred from the owner calls. */
typedef struct {
    u8 *owner;
    u8 pad04[0x54];
    u8 f58;
    u8 pad59[0x17];
    u8 f70, f71;
    u8 pad72[14];
    s128 current, override, original;
    u8 padB0[0x28];
    s32 useOverride, timer;
    u8 padE0[4];
    f32 speed, turn;
    u8 padEC[0x28];
    s32 voiceLine;
    const char *soundName;
} State;

s128 PlayerBody_getRightDirection(void *);
/* This call loads the turn constant into f12 as well as the vector into a1. */
void Heading_turnTo(void *, s128, f32);
void Swing_renewSerial(State *);
void PlayerBody_startSlide(void *, f32);
/* The slot address is passed in a0 even though the check only reads a global. */
s32 PlayerEffects_isVoiceDelayOver(void *);
void PlayerEffects_say(void *, s32);
void PlayerEffects_playSoundAtBody(void *, const char *);

/* Starts a swing in the chosen direction, assigns an attack number, applies the slide and plays any available voice
 * and sound cues. */
void Swing_begin(State *self)
{
    self->f70 = 0;
    self->f71 = 0;
    u8 *owner = self->owner;
    self->f58 = 0;
    void *slot = owner + 0x3D0;
    s128 pos = PlayerBody_getRightDirection(owner);
    s128 current = *(self->useOverride ? &self->override : &pos);

    self->original = pos;
    self->current = current;
    if (self->turn != 0.0f)
        Heading_turnTo(owner + 0xE0, current, 20.943947f);
    Swing_renewSerial(self);
    PlayerBody_startSlide(owner, self->speed * -78.0f);
    *(s32 *)(owner + 0x844) = 0;

    if (PlayerEffects_isVoiceDelayOver(slot))
        PlayerEffects_say(slot, self->voiceLine);
    if (self->soundName)
        PlayerEffects_playSoundAtBody(slot, self->soundName);
    self->timer = 0;
}
