/*
 * Belongs to ground.cpp: the constructors of the two states that have a view inside of them. They only match with -fforce-addr, with which
 * all addresses inside of a new object are counted from its start.
 */
#include "game/player/player.h"
#include "game/player/ground.h"

extern const ShortName WARPIN asm("D_0070FC60");        /* "Warpin" */
extern const ShortName CLEAR asm("D_0070FD30");         /* "Clear" */

PlayerWarpin::PlayerWarpin(PlayerBody *body, f32 time)
    : PlayerState(WARPIN, body), step(&PlayerWarpin::begin), time(time), flashFrames(0), lightFrames(0), appearFrames(0),
      dropFrames(0), camera(this)
{
}

PlayerClear::PlayerClear(PlayerBody *body)
    : PlayerState(CLEAR, body), step(&PlayerClear::begin), rises(false),
#ifndef VERSION_SCPS_15096
      smileFrames(0), sparkFrames(0),
#endif
      camera(this)
{
    falls = PlayerBody_isInAir(body);
}
