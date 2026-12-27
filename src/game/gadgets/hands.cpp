/*
 * No gadget in the hand: gadget number 0 and the swings of a player who has lost the net or the club. The classes and the
 * functions that the original had inside them are in include/game/gadgets/hands.h.
 */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/gadgets/hands.h"

/* The hands become the current gadget: the player goes back to the usual motions. */
void Hands::onSelect()
{
    PlayerBody_setHold(player, 0);
}

/* Lets the player notice the empty hand while a swing plays: another face at frame 19, a voice line at 32 and the last face
 * at 33. Called every frame of all three swings with the step that was reached (HandsReaction); returns the new one. */
s32 hands_updateReaction(PlayerBody *player, s32 reaction)
{
    f32 frame = PlayerBody_getMotionFrame(player);
    if (reaction == REACTION_NONE && frame >= 19.0f) {
        reaction = REACTION_FIRST_FACE;
        PlayerFace_setMood(&player->face, 1);
    }
    if (reaction == REACTION_FIRST_FACE && frame >= 32.0f) {
        reaction = REACTION_VOICE;
        PlayerEffects_say(&player->effects, VOICE_EMPTY_HAND);
    }
    if (reaction == REACTION_VOICE && frame >= 33.0f) {
        reaction = REACTION_LAST_FACE;
        PlayerFace_setMood(&player->face, 11);
    }
    return reaction;
}

/* A new swing on the ground: for hands_createSwing, and after a swing in the air. */
HandsStandSwing *HandsStandSwing_create(PlayerBody *player)
{
    return new HandsStandSwing(player);
}

/* The player's clothes make the hands: the normal ones beside all other gadgets, two costumes as their only one. */
Hands *Hands_create(PlayerBody *player)
{
    return new Hands(player);
}

/* A new swing if the right stick asks for one, else 0. The usual state of the player (NormalCostumeState_chooseAttack) has such a
 * function for each gadget and calls the one of the current gadget every frame; this is number 0 (D_0070DD90). */
PlayerState *hands_createSwing(const PlayerState *state)
{
    PlayerBody *player = state->body;
    PlayerState *swing = 0;
    if (PlayerBody_wantsLieSwing(player))
        swing = new HandsLieSwing(player);
    else if (PlayerBody_wantsJumpSwing(player))
        swing = new HandsJumpSwing(player);
    else if (PlayerBody_wantsStandSwing(player))
        swing = HandsStandSwing_create(player);
    return swing;
}
