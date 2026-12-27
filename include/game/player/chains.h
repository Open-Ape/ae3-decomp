#ifndef GAME_PLAYER_CHAINS_H
#define GAME_PLAYER_CHAINS_H

/* Chains of joints that swing after the player: cloth, hair, ribbons. A costume describes them once, when it is put on. */

#include "game/gadgets/vector.h"
#include "game/player/model.h"

/* matching device: the setup is handed over by value here, by reference in model.h. */
void ModelChains_add(void *chains, s32 slot, ChainSetup setup, s32 visitor) asm("ModelChains_add");

/* Describes one chain. gain: radians for each unit that a link moves; stretch: how much longer or shorter it can get. */
static inline ChainSetup chain(s32 count, const ChainLink *links, const char *prefix, const char *root, u128 offset, u128 up,
                               f32 gain, f32 stretch)
{
    ChainSetup setup;
    setup.count = count;
    setup.links = links;
    setup.prefix = prefix;
    setup.root = root;
    setup.offset = offset;
    setup.up = up;
    setup.gain = gain;
    setup.stretch = stretch;
    /* matching device: the block is copied once more, as a class with a constructor would be. */
    ChainSetup result = setup;
    return result;
}

/* The direction (0, 1, 0). */
static inline u128 chainUp()
{
    /* matching device: the second operand is a copy of vf0. */
    Vector base = vf0;
    Vector v;
    v = __builtin_mips5900_vsub(13, vf0, base, v);
    v = __builtin_mips5900_vaddbc(2, vf0, base, 8, v);
    return (u128)v;
}

#endif
