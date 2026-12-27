#ifndef GAME_EFFECTS_EFFECT_FILE_H
#define GAME_EFFECTS_EFFECT_FILE_H

/*
 * What the game itself adds to the effect system: loading the files with descriptions and textures, moving and drawing the
 * effects in each field as a step of a scene, and a few effects that need no particles because they change the whole picture:
 *
 *   screenGhost       the last picture, slightly larger, shines through the new one
 *   cameraPunch       the camera in use jumps towards what it looks at and changes its angle of view
 *   screenDarkness    the picture gets darker
 *
 * Each of these three grows and fades again within its duration (pulse_shape); there is only one of each, so starting it anew
 * replaces the old one. All times are in seconds.
 */

#include "game/types.h"

/* Values for the register ALPHA of the graphics chip, for screen_drawColor. */
enum ScreenBlend {
    BLEND_TAKE_AWAY = 0x46,     /* picture * (1 - alpha): the color does not matter */
    BLEND_ADD_ON = 0x48         /* picture + color * alpha */
};

#ifdef __cplusplus
extern "C" {
#endif

/* --- Loading --- */

/* Loads all files of the type "eft" (textures) that match the first name and all of the type "eff" (descriptions) that match
 * the second. group: the name of an EffectGroup, see effectGroup_ofName. */
void effects_loadPacks(const char *textures, const char *descriptions, const char *group);
void effects_unloadPacks(const char *group);
/* The EffectGroup (effect_data.h) with this name; EFFECTS_AREA for any unknown name. */
s32 effectGroup_ofName(const char *name);

/* --- Everything stops --- */

void effects_removeAllAndScreen();

/* --- Effects without particles --- */

void screenEffects_update();
void screenEffects_stop();

/* strength: 0 to 1: how much of the last picture is seen at the peak. The color and the scale are set back. */
void screenGhost_start(f32 duration, f32 strength);
/* Four bytes: red, green, blue, alpha; 0x80 in each is neutral. */
void screenGhost_setColor(s64 color);
void screenGhost_setRandomScale(f32 min, f32 max);

/* forward: how far the eye goes towards the point it looks at; angle: degrees more for the field of view. */
void cameraPunch_start(f32 duration, f32 forward, f32 angle);

/* strength: 0 to 1, 1 is black. Does nothing if the duration is 0. */
void screenDarkness_start(f32 duration, f32 strength);
/* For a duration of 0.5 the same without the first half: it is darkest at once. For other durations it begins elsewhere. */
void screenDarkness_startAtPeak(f32 duration, f32 strength);

/* Lines that run together in the middle of the picture. */
void effects_playFocusLines();

/* For this field only: a color over the whole picture. alpha: 0x80 is 1; blend: ScreenBlend. */
void screen_drawColor(s32 red, s32 green, s32 blue, s32 alpha, s32 blend);
void screen_darken(f32 strength);
void screen_flashRed();
void screen_flashWhite();

#ifdef __cplusplus
}
#endif

#endif
