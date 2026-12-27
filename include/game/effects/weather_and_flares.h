#ifndef GAME_EFFECTS_WEATHER_AND_FLARES_H
#define GAME_EFFECTS_WEATHER_AND_FLARES_H

/*
 * Snow, rain, mist and lens flares. The scripts of the stages switch them on with set_scene_eff ("snow", "rain", "mist",
 * "lensflare"). The scene keeps one small object for such an effect (area models, file scene); it counts the movement and calls
 * one function of this file each time the scene is drawn.
 *
 * Snow, rain and mist work in the same way. Only a box in front of the camera is filled with particles. A particle that
 * leaves the box on one side comes back on the opposite one, so the box can follow the camera and the weather seems to fill the
 * whole stage. There is no list of particles: a small program in the vector unit makes the same random places again each time
 * and adds the movement to them.
 */

#include "game/types.h"

struct RenderLayer;             /* a layer of the picture: takes packets and draws them in their order */

/* One of the ten pictures of a lens flare. */
struct LensFlareSprite {
    simd::Octaword texture;     /* 0x00: "stg_eff_flare1" to "stg_eff_flare4" */
    u32 color;                  /* 0x20: red, green, blue from the lowest byte up; 0x80 is the color of the picture itself */
    u32 textureSize;            /* 0x24: width and height of the picture in its texture */
    f32 height;                 /* 0x28: on the screen, in lines */
    f32 position;               /* 0x2C: 0: at the light; 1: in the middle of the screen; above 1: on the other side of it */
};

/* sizeof is 0x30. */

extern "C" {
/*
 * The arguments that snow and mist share are settings of the scripts, here with their names:
 *   box          BOX_SIZE: the size of the box with the particles, in units of the stage
 *   count        PARTICLE_NUM: how many particles are in the box
 *   moved        how far they have moved, in boxes (0 to 1 for each axis); the scene adds SPEED to it in each field
 *   size         PARTICLE_SIZE: width and height of a particle
 *   maximum      MAX_POS: the end of the region with this weather; the box stays inside of the region
 *   minimum      MIN_POS: its beginning
 */

/* phase: an angle from 0 to 2 pi; the flakes swing with it. */
void weather_drawSnow(RenderLayer *layer, u128 box, s32 count, u128 moved, u128 size, u128 maximum, u128 minimum, f32 phase);
void weather_drawMist(RenderLayer *layer, u128 box, s32 count, u128 moved, u128 size, u128 maximum, u128 minimum);

/* The rain has no settings: the scene gives 500 drops, a boxSize of 300 (the same for all axes) and the streak (0, -20, 0),
 * which leads from one end of a drop to the other. */
void weather_drawRain(RenderLayer *layer, s32 boxSize, s32 count, u128 moved, u128 streak);

/* direction: from the camera to the light, of any length. */
void lensFlare_draw(RenderLayer *layer, u128 direction);

/* Writes a quad with a texture into a packet and returns the new end of the packet. The corners are values of the register XYZ2
 * of the graphics chip (x and y in 1/16, z above them), the texture places values of UV (in 1/16), color is RGBAQ. */
u64 *packet_writeTexturedQuad(u64 *packet, u64 corner0, u64 corner1, u64 corner2, u64 corner3,
                              u64 place0, u64 place1, u64 place2, u64 place3, u64 color);

extern LensFlareSprite lensFlare_sprites[10];
}

#endif
