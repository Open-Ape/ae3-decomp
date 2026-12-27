#ifndef GAME_GAME_CHIP_HELPERS_H
#define GAME_GAME_CHIP_HELPERS_H

/*
 * Small helpers for the items that lie in a stage (chips, biscuits, pellets; see chip_items.h): what kind each number is, the
 * label for testing, and whether a point is in water.
 */

#include "game/types.h"

/* The kinds of items, as the labels call them. */
typedef enum ChipKind {
    CHIP_1 = 0,                 /* a chip that counts 1 */
    CHIP_5 = 1,
    CHIP_10 = 2,
    CHIP_100 = 3,
    CHIP_LIFE = 4,              /* a small biscuit */
    CHIP_LIFE_FULL = 5,         /* a large one */
    CHIP_AMMO_NORMAL = 6,       /* pellets for the Slingback Shooter */
    CHIP_AMMO_BOMB = 7,
    CHIP_AMMO_HOMING = 8,
    CHIP_1UP = 9,               /* one more life */
    CHIP_ENERGY = 10,           /* energy for a change of clothes */
    CHIP_ENERGY_FULL = 11,
    CHIP_KIND_COUNT = 12
} ChipKind;

#ifdef __cplusplus

extern "C" {
/* Draws a mark in the color of the kind and its name 3 units above it. For testing; an item without a model shows it. */
void chip_drawLabel(u128 position, s32 kind);
s32 isInWater(u128 point);
/* The height of the upper side of the water, lava, ... in which the point is; without any, the height of the point itself. */
f32 getSurfaceAbove(u128 point);
}

#endif

#endif
