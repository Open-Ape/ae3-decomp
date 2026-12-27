/*
 * Belongs to states.cpp: two functions that only match with the options in build.flags. With -fforce-addr the compiler counts all
 * addresses inside of a new object from its start.
 */
#include "game/player/player.h"

static const ShortName DEBUG_MOVE = { "DebugMove" };

inline PlayerDebugMove::PlayerDebugMove(PlayerBody *body) : PlayerState(DEBUG_MOVE, body), step(&PlayerDebugMove::begin), camera(this)
{
}

/* The state "DebugMove". A costume asks for it when INPUT_DEBUG_MOVE is held, which only works while the game is tested. */
extern "C" PlayerState *PlayerDebugMove_create(PlayerBody *body)
{
    return new PlayerDebugMove(body);
}

/*
 * How far away monkeys notice the player: 0 to 9, for the columns vis_dist0 to vis_dist9 of monkeyprofile.exdb. It follows from
 * the action, whose numbers are in this order; a splash or a noise can change it for some frames.
 */
extern "C" s32 PlayerInterface_getVisibility(PlayerInterface *self)
{
    PlayerBody *body = self->player->body;
    if (__builtin_expect(body->visibilityFrames > 0, 0))
        return body->visibility;
    const s32 lastAction[10] = { 0, 6, 9, 13, 16, 20, 25, 30, 33, 42 };
    s32 action = body->action;
    s32 i = 9;
    const s32 *last = lastAction + 9;
    do {
        if (*last < action)
            return i;
        --last;
        /* matching device: the address is counted down before the number. */
        asm("" : : "r"(last));
    } while (--i >= 0);
    return 6;
}
