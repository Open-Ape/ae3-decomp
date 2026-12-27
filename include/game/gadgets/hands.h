#ifndef GAME_GADGETS_HANDS_H
#define GAME_GADGETS_HANDS_H

/*
 * Hands: gadget number 0 ("hnd"), which stands for no gadget at all. The player has it when the chosen net or club is lost
 * (NormalCostume_loseGadget, NormalCostume_takeGadget), and in two costumes without a weapon: COSTUME_MONKEY, and COSTUME_HERO for
 * the boy. It has no model.
 *
 * In the normal clothes the right stick still makes the player swing, with the motions "lst_s_clb1" to 3 ("lst": probably
 * lost), but these swings hit nothing: Swing::hitFrom keeps its -1. Towards the end of the motion the player notices the
 * empty hand (hands_updateReaction).
 *
 * StandSwing, LieSwing and JumpSwing are the original names of the three swings. Other gadgets have swings with the same names,
 * so here they begin with Hands.
 */

#include "game/gadgets/gadget.h"

struct Hands : Gadget {
    inline Hands(PlayerBody *owner);
    inline virtual ~Hands();
    virtual void onSelect();
};                                  /* 0x80 */

/* How far the reaction of the player to the empty hand has come. The frames are frames of the motion. */
enum HandsReaction {
    REACTION_NONE = 0,
    REACTION_FIRST_FACE = 1,        /* from frame 19 */
    REACTION_VOICE = 2,             /* from frame 32 */
    REACTION_LAST_FACE = 3          /* from frame 33 */
};

/* A swing on the ground. After frame 40 walking, jumping or lying down ends it. */
struct HandsStandSwing : SwingAction {
    s32 reaction;                   /* 0x168: HandsReaction */

    inline HandsStandSwing(PlayerBody *player);
    inline virtual ~HandsStandSwing();
    inline virtual void beginSwing();
    inline virtual PlayerState *updateSwing();
};                                  /* 0x170 */

/* A swing while the player lies on the ground. After frame 40 the player can crawl away, which ends it. */
struct HandsLieSwing : SwingAction {
    s32 reaction;                   /* 0x168: HandsReaction */

    inline HandsLieSwing(PlayerBody *player);
    inline virtual ~HandsLieSwing();
    inline virtual void beginSwing();
    inline virtual PlayerState *updateSwing();
};                                  /* 0x170 */

/* A swing in the air. If the player wants to swing when the feet touch the ground, a HandsStandSwing follows. */
struct HandsJumpSwing : SwingAction {
    s32 reaction;                   /* 0x168: HandsReaction */

    inline HandsJumpSwing(PlayerBody *player);
    inline virtual ~HandsJumpSwing();
    inline virtual void beginSwing();
    inline virtual PlayerState *updateSwing();
    inline virtual PlayerState *land();
};                                  /* 0x170 */

extern "C" {
Hands *Hands_create(PlayerBody *player);
HandsStandSwing *HandsStandSwing_create(PlayerBody *player);
PlayerState *hands_createSwing(const PlayerState *state);
s32 hands_updateReaction(PlayerBody *player, s32 reaction);
}

/* The rest of this file is the functions that the original had inside the classes. */

/* ---- Hands ---- */

/* matching device: written as a function, because simd::Octaword() in its place is cleared with a call of memset. */
static inline simd::Octaword emptyName()
{
    simd::Octaword name;
    name.lo = 0;
    name.hi = 0;
    return name;
}

/* The name of the model is empty: there is none. */
inline Hands::Hands(PlayerBody *owner) : Gadget(emptyName(), owner, GADGET_HANDS) {}

inline Hands::~Hands() {}

/* ---- The three swings ---- */

/* Lines for PlayerEffects_say: the shout at the start of a swing, and the one in hands_updateReaction. */
enum HandsVoice {
    VOICE_CLUB_SWING = 3,           /* "PC_VO_MECHBO_Swing" */
    VOICE_EMPTY_HAND = 15           /* "PC_VO_GachaMech_Swing" */
};

/* The numbers are for the code that all swings share, see struct Swing. */
inline HandsStandSwing::HandsStandSwing(PlayerBody *player) : SwingAction(NAME16("StandSwing"), player), reaction(REACTION_NONE)
{
    swing.brake = 2.0f;
    swing.voice = VOICE_CLUB_SWING;
    swing.sound = "Mech_MECHBO_Swing";
    swing.noticeReach = 1;          /* monkeys up to 30 units in front of the player get a message */
    swing.cancelFrame = 40.0f;
    swing.nextAction = REQUEST_MOVE | REQUEST_JUMP | REQUEST_LIE;
}

inline HandsStandSwing::~HandsStandSwing() {}

/* The player does not turn into the direction of the stick, and lies down again at the end. */
inline HandsLieSwing::HandsLieSwing(PlayerBody *player) : SwingAction(NAME16("LieSwing"), player), reaction(REACTION_NONE)
{
    swing.turnSpeed = 0.0f;
    swing.brake = 2.0f;
    swing.voice = VOICE_CLUB_SWING;
    swing.sound = "Mech_MECHBO_Swing";
    swing.noticeReach = 3;          /* the same up to 20 units */
    swing.cancelFrame = 40.0f;
    swing.nextAction = REQUEST_MOVE;
    swing.flags = SWING_LIES_AGAIN;
}

inline HandsLieSwing::~HandsLieSwing() {}

/* Only the ground or the end of the motion ends this one: cancelFrame keeps its -1. */
inline HandsJumpSwing::HandsJumpSwing(PlayerBody *player) : SwingAction(NAME16("JumpSwing"), player), reaction(REACTION_NONE)
{
    swing.voice = VOICE_CLUB_SWING;
    swing.sound = "Mech_MECHBO_Swing";
    swing.noticeReach = 2;          /* the same up to 30 units, and further up and down */
}

inline HandsJumpSwing::~HandsJumpSwing() {}

/* Starts the motion, once at the beginning of the swing. */
inline void HandsStandSwing::beginSwing()
{
    PlayerBody *player = this->body;
    PlainMotionClip clip;
    playerMotion_makeWhole(&clip, "lst_s_clb1");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &clip, 0, 1.0f)->newest->tracks[0].once = 1;
}

/* Every frame. Returns 0: the code that all swings share decides what follows. The same in the other two. */
inline PlayerState *HandsStandSwing::updateSwing()
{
    reaction = hands_updateReaction(body, reaction);
    return 0;
}

/* Starts the motion. */
inline void HandsLieSwing::beginSwing()
{
    PlayerBody *player = this->body;
    PlainMotionClip clip;
    PlainMotionPart whole;
    MotionPart_constructWithRate(&whole, 1.0f);
    playerMotion_make(&clip, "lst_s_clb2", &whole);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &clip, 0, 1.0f)->newest->tracks[0].once = 1;
}

inline PlayerState *HandsLieSwing::updateSwing()
{
    reaction = hands_updateReaction(body, reaction);
    return 0;
}

/* Starts the motion. */
inline void HandsJumpSwing::beginSwing()
{
    PlayerBody *player = this->body;
    /* matching device: the original has room for a second clip on the stack, probably a temporary copy. */
    PlainMotionClip unused, clip;
    player->action = ACTION_JUMP;
    MotionPlayer *motions = PlayerBody_getMotionPlayer(player);
    playerMotion_makeWhole(&clip, "lst_s_clb3");
    MotionPlayer_queueMotion(motions, &clip, 0, 1.0f)->newest->tracks[0].once = 1;
}

/* The player is drawn 3 units higher during the swing. */
inline PlayerState *HandsJumpSwing::updateSwing()
{
    PlayerBody *player = this->body;
    /* matching device: the vector (0, 3, 0, 0). makeVecHighFirst packs z and w first, the original has x and y first here. */
    VectorWords xy = (VectorWords)packPair(0.0f, 3.0f);
    VectorWords zw = (VectorWords)packPair(0.0f, 0.0f);
    player->mover.shift = (u128)__builtin_mips5900_ppacw(zw, xy);
    reaction = hands_updateReaction(player, reaction);
    return 0;
}

/* The feet touch the ground: the next swing if the player wants one, else 0 and the player just lands. */
inline PlayerState *HandsJumpSwing::land()
{
    if (!SwingAction_wantsNext(this))
        return 0;
    return HandsStandSwing_create(body);
}

#endif
