#ifndef GAME_MODELS_SHADOW_H
#define GAME_MODELS_SHADOW_H

/*
 * The dark spots on the ground below monkeys, enemies, vehicles and shots.
 *
 * In every frame each object asks for its shadow again, mostly in preDraw (shadow_add...). shadow_draw, which the stage calls
 * once in a frame, looks for the ground below the object, lays a spot on it and empties the list. At most 128 shadows can be
 * asked for in a frame and 64 are drawn; what is too much gets none.
 *
 * alpha: how dark, 0 to 1. owner: the object itself, so that its own shape does not count as ground. A shadow is left out when it
 * is farther than the clip distance from the camera; the player always has one.
 */

#include "game/types.h"
#include "game/entity.h"
#include "game/models/i3d.h"

struct Render;                  /* a frame of the graphics library */

/* The two textures. */
enum ShadowTexture {
    SHADOW_ROUND = 0,           /* "shadow_default" */
    SHADOW_SQUARE = 1           /* "shadow_square" */
};

/* matching device: a position as the compiler's type for four words. u128 gives another order of instructions. */
typedef int ShadowWords __attribute__((vector_size(16)));

extern "C" {
/* Start and end of a stage or menu. isFlat: 1 draws only a flat square, which hangs over the edges of the ground; six stages
 * and some menus do that. 0 cuts the shadow at the edges (see shadow.cpp). */
void shadow_start(s32 isFlat);
void shadow_stop();
void shadow_setClipFar(f32 distance);                   /* 400 at the start */
void shadow_draw(Render *render);

/* On the ground below a position, not deeper than depth; paler the deeper the ground is. */
void shadow_addBelow(u128 position, Entity *owner, f32 size, f32 depth);
/* Where the line from one point to another meets the ground. w of the points: the size there. */
void shadow_addAlongRay(u128 from, u128 to, Entity *owner, f32 nearAlpha, f32 farAlpha);
/* For something long: a stretched spot below the line between two points. */
void shadow_addUnderLine(u128 from, u128 to, Entity *owner, bool isEven, f32 depth, f32 width, f32 alpha);
/* At a place that the caller knows already. */
void shadow_addAt(const Matrix *place, f32 size, f32 alpha);

/* For callers that draw it themselves: the place of a spot on the ground. 0 if there is no ground. */
s32 shadow_getPlaceBelow(ShadowWords position, Matrix *out, f32 *alpha, f32 depth);
s32 shadow_getPlaceUnderLine(ShadowWords from, ShadowWords to, Matrix *out, f32 depth, f32 width);

/* Not used by the game. */
void shadow_setTexture(s32 texture);                    /* for the shadows that are asked for from now on */
void shadow_setOff(s32 isOff);
}

#endif
