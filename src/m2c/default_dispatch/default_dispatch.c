#include "common.h"

extern s32 sound_playAt(void *, s128, s32, s32, s32, s32, s32, f32);

/* Plays a positional sound with the supplied scale for Butanko and returns the sound handle. */
s32 butanko_playSound(void *self, s128 value, f32 scale)
{
    return sound_playAt(self, value, 0x40, 0x40, 0, 0, 0, scale);
}

/* Plays a positional sound with the supplied scale for the thief and returns the sound handle. */
s32 thief_playSound(void *self, s128 value, f32 scale)
{
    return sound_playAt(self, value, 0x40, 0x40, 0, 0, 0, scale);
}

/* Plays a sound at the supplied position and scale with the default settings and returns its handle. */
s32 groundGenerator_playSound(void *self, s128 value, f32 scale)
{
    return sound_playAt(self, value, 0x40, 0x40, 0, 0, 0, scale);
}

/* Plays a sound at the supplied position and scale with the default settings and returns its handle. */
s32 skyGenerator_playSound(void *self, s128 value, f32 scale)
{
    return sound_playAt(self, value, 0x40, 0x40, 0, 0, 0, scale);
}

/* Plays a sound at the supplied position and scale with the default settings and returns its handle. */
s32 cameraEnemy_playSound(void *self, s128 value, f32 scale)
{
    return sound_playAt(self, value, 0x40, 0x40, 0, 0, 0, scale);
}

/* Plays a positional sound at the supplied volume with the standard enemy settings and returns its handle. */
s32 powerLoader_playSound(void *self, s128 value, f32 scale)
{
    return sound_playAt(self, value, 0x40, 0x40, 0, 0, 0, scale);
}

/* Plays a positional sound at the supplied volume with the standard enemy settings and returns its handle. */
s32 shieldRobot_playSound(void *self, s128 value, f32 scale)
{
    return sound_playAt(self, value, 0x40, 0x40, 0, 0, 0, scale);
}

/* Plays a shield sound at the supplied position with the requested scale and default sound settings. */
s32 shi_shield_playSound(void *self, s128 value, f32 scale)
{
    return sound_playAt(self, value, 0x40, 0x40, 0, 0, 0, scale);
}

/* Plays a positional robot sound with the supplied scale and default sound settings. */
s32 srb_playSound(void *self, s128 value, f32 scale)
{
    return sound_playAt(self, value, 0x40, 0x40, 0, 0, 0, scale);
}

/* Plays a positional UFO sound with the supplied scale and default sound settings. */
s32 sufo_playSound(void *self, s128 value, f32 scale)
{
    return sound_playAt(self, value, 0x40, 0x40, 0, 0, 0, scale);
}

/* Plays a sound of the elephant by its name at a given place. */
s32 elephant_playSound(void *self, s128 value, f32 scale)
{
    return sound_playAt(self, value, 0x40, 0x40, 0, 0, 0, scale);
}
