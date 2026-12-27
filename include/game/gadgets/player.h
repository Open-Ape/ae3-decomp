#ifndef GAME_GADGETS_PLAYER_H
#define GAME_GADGETS_PLAYER_H

/*
 * What the gadgets need of the player besides the headers in include/game/player/: names of parts and motions, the enemies
 * that a gadget looks for, and more values of some enums there.
 */

#include "game/gadgets/track.h"
#include "game/player/config.h"
#include "game/player/player.h"

struct Gadget;

/* Names that are known when the game is compiled: static const Name32 BAG = {"jnt_net1"}; ... BAG.name */
union Name16 {
    char text[16];
    u128 name;
};

union Name32 {
    char text[32];
    simd::Octaword name;
};

/* The same without a name of its own, where it is used: NAME16("StandSwing"). The compiler puts the text between the other
 * constants of the function, as in the original. */
#define NAME16(text) (((const Name16){text}).name)

/* A copy of such a name that the function can hand on. */
struct NameCopy : simd::Octaword {
    NameCopy(const Name32 &constant)
    {
        /* matching device: copied as packed words, which the compiler may move past the loads of pointers. */
        const VectorWords *from = (const VectorWords *)&constant;
        VectorWords *to = (VectorWords *)this;
        to[0] = from[0];
        to[1] = from[1];
    }
};

/* An effect that runs: its place in the table of effects, and a number that tells it from an older one in the same place.
 * -1, -1 is no effect. */
struct EffectNumber {
    s16 index, serial;
};

struct EffectHandle : EffectNumber {
    EffectHandle()
    {
        index = -1;
        serial = -1;
    }
};

/* Two more names for GadgetKind (include/game/player/costume.h). */
enum {
    GADGET_RC_CAR = GADGET_CAR,
    GADGET_COSTUME = GADGET_WEAPON
};

/* Which part of a motion to play. */
struct PlainMotionPart {
    f32 first, last;        /* seconds */
    f32 rate;               /* speed of this part, 1 is normal; below 0 it plays backwards */
};

/* A name with such a part. Both are the same as MotionPart and MotionClip in include/game/player/model.h, but without constructors: the
 * gadgets make them with the functions below. */
struct PlainMotionClip {
    simd::Octaword name;
    PlainMotionPart part;           /* 0x20 */
    s32 number;                     /* 0x2C */
};

/* A monkey or another enemy in a list of targets. The class belongs to the area player. */
struct Target {
    virtual void virtual_00();
    virtual void virtual_04();
    virtual void virtual_08();
    virtual void virtual_0C();
    virtual void virtual_10();
    virtual u8 breaksFree();        /* 0x14: it cannot be held (CatchTarget_Monkey_breaksFree: unknown_68 is below a limit of its own) */

    u8 unknown_04[0x0C];
    u128 position;          /* 0x10 */
    u128 aimPoint;                  /* 0x20: where one aims at it: its point "target", or 6 units above its place */
    Vector body;            /* 0x30 */
    u8 unknown_40[0x28];
    f32 unknown_68;                 /* 0x68: the more, the more rarely the player flinches after a miss */
    u8 unknown_6C[4];
    s32 kind;                       /* 0x70: how it is caught (CatchKind) */
    s32 unknown_74;
    s32 state;              /* 0x78 */
};

/* A list of enemies that a weapon aims at. AimList_findTargets fills it with the best ones. The class belongs to the area
 * player. */
struct AimList {
    Target **items;
    s32 count;
    s32 limit;

    AimList(s32 most);
    virtual ~AimList();
};

/* The monkeys in reach of the gadget (AimList_findTargets fills the list, the best one first). */
struct CatchList : AimList {
    u8 unknown_10[8];
    u32 kind;                       /* 0x18: what the list was made for (CatchKind) */
    s32 current;                    /* 0x1C: index of the one that is dealt with */

    CatchList();
};

/* Which shapes a search looks at: a mask for FoundObjects_constructInSphere. The bits are no EntityKind; what they stand for is known from those
 * who search. */
enum SearchKind {
    SEARCH_SHOOTABLE = 4,           /* everything that the slingshot can aim at */
    SEARCH_MONKEYS = 8
};

/* Where a gadget looks for enemies: a cone. */
struct SearchCone {
    u128 tip;                       /* in the world; PlayerBody_findCatchTargets does not read it and uses the player's chest */
    u128 direction;
    s32 kinds;                      /* SearchKind */
    f32 range;
    f32 angle;                      /* to each side */
    f32 height;                     /* up and down */

    SearchCone() {}
    SearchCone(u128 point, const u128 &axis, s32 what, f32 distance, f32 side, f32 upDown)
        : tip(point), direction(axis), kinds(what), range(distance), angle(side), height(upDown)
    {
    }

    /* For PlayerBody_findCatchTargets, which puts the tip at the chest itself. */
    SearchCone(const u128 &axis, s32 what, f32 distance, f32 side, f32 upDown)
    {
        kinds = what;
        range = distance;
        angle = side;
        height = upDown;
        tip = 0;
        direction = axis;
    }

    /* The same angle to all sides. */
    SearchCone(u128 point, u128 axis, s32 what, f32 distance, f32 side)
        : tip(point), direction(axis), kinds(what), range(distance), angle(side), height(0.0f)
    {
    }
};

enum StageTrait {
    STAGE_BOSS = 0x80               /* the name of the stage begins with "boss" or "specter" */
};

/* More of PlayerStateFlag, as the gadgets use it. */
enum GadgetStateFlag {
    STATE_UNKNOWN_0400 = 0x400,     /* taking another gadget ends the state at once (NormalCostumeState_chooseAttack); the net sets it
                                       whenever it clears STATE_KEEPS_GADGET */
    STATE_NO_QUICK_CHOICE = 0x800,  /* the quick choice of the gadget does not open */
    STATE_HAS_HIT = 0x2000          /* the swing has hit something and does not bounce off walls any more */
};

/* More of PlayerInput. */
enum GadgetInput {
    INPUT_MOVE_FREELY = 3,          /* INPUT_MOVE, and the stick may move the player now */
    INPUT_COSTUME = 7,              /* the button that puts a costume on or takes it off */
    INPUT_L3_HELD = 13,
    INPUT_GADGET_1 = 15,            /* 15 to 18: one of the four gadget buttons */
    INPUT_R3_PRESSED = 19,
    INPUT_R3_HELD = 20,             /* the same as INPUT_HIDE */
    INPUT_R3_ALONE = 21,            /* R3 was pressed while the right stick was less than a quarter of its way */
    INPUT_PULL = 22,                /* the right stick is pushed; the same as INPUT_AIM */
    INPUT_R3 = 23,                  /* R3 was pressed now */
    INPUT_SCOPE = 26,               /* L2 was pressed now; the same as INPUT_L2 */
    INPUT_ANY_BUTTON = 27,          /* one of the buttons with a sign, L1, L2, R1 or R2 was pressed now */
    INPUT_L2 = 28,
    INPUT_LEAVE_VIEW = 29           /* L2, R1 or R2 was pressed now */
};

/* PlayerBody::stepPhase during a swing: the hand or foot whose turn it is. Which is left and which is right is not known. */
enum PlayerSide {
    SIDE_0 = 0,
    SIDE_1 = 1,
    SIDE_LARGEST = 0x7FFFFFFF       /* the enum is a whole word */
};

struct GadgetModel;

/* A chain of bones that swings, as far as it is known here. */
struct HangingChain {
    u8 unknown_00[0x4D];
    bool active;                    /* 0x4D */
};

/* The part of the player's model behind PlayerModel::chains, as far as the net uses it. */
struct ModelParts {
    u8 unknown_00[0x10];
    Vector offset;                  /* 0x10: moves the picture of the player, probably */
    HangingChain *chains[2];        /* 0x20: what hangs on the model: hair, a muffler, ... (ModelChains_add makes them) */
};

extern "C" {
/* Time: the picture has 60 or 50 frames per second (game_pictureRate, game_pictureTime); motions are counted in frames of 1/60 second. */

/* Motions of the player */
MotionPlayer *PlayerBody_getMotionPlayer(PlayerBody *); /* the motions of the player, to start a new one */
f32 PlayerBody_getMotionLength(PlayerBody *);           /* length of the motion in frames */
void MotionPart_constructWithRate(PlainMotionPart *part, f32 rate);         /* the whole motion */
void MotionPart_constructFromFrame(PlainMotionPart *part, f32 rate, f32 frame); /* from this frame to the end of the motion */
void MotionPart_constructBetweenFrames(PlainMotionPart *part, f32 rate, f32 first, f32 last); /* between two frames */
/* Starts a motion and blends from the one that plays into it. */

/* What the player does */
void PlayerBody_moveInAir(PlayerBody *);                /* one frame of falling: gravity and landing */
f32 PlayerBody_getLeftLength(PlayerBody *);             /* how far the left stick is moved, 0 to 1 */
f32 PlayerBody_getRightLength(PlayerBody *);            /* how far the right stick is moved, 0 to 1 */
u128 PlayerBody_getLeftDirection(PlayerBody *);         /* where the left stick points to in the world */
u128 PlayerBody_getRightDirection(PlayerBody *);        /* the same for the right stick */
void PlayerBody_closeGadgetSelect(PlayerBody *);        /* closes the quick choice of the gadget; the button keeps the new one */
void PlayerBody_slowDown(PlayerBody *, f32 factor);     /* multiplies the speed along the ground; 0 stops the player */
void PlayerBody_playLanding(PlayerBody *);                       /* the motion of coming down to the ground */
/* Moves the player by this distance (units, below 0 backwards) in so many seconds; the curve gives the part of the way. */
void PlayerBody_setHold(PlayerBody *, s32 pose);        /* how the gadget is held, which chooses the motions: 0, 1 or 2 */
/* on 1: a swinging part (PlayerModel::chains) follows the motion, 0: it swings by itself again */
void PlayerFace_setMood(PlayerFace *, s32 next);
s32 PlayerBody_wantsLieSwing(PlayerBody *);             /* the player lies and may use a gadget */
s32 PlayerBody_wantsJumpSwing(PlayerBody *);            /* the player is in the air and may use a gadget */
s32 PlayerBody_wantsStandSwing(PlayerBody *);           /* the player stands and may use a gadget */
s32 PlayerBody_drivesCar(PlayerBody *);                 /* the gadget in the hand is the RC Car */
s32 stage_isZeroA();                                    /* this is the stage "zero_a" */

s32 PlayerBody_isBelowTakeOff(PlayerBody *);            /* the player has flown already, or has fallen more than 3 units */
void PlayerBody_turnToLeft(PlayerBody *, f32 speed);    /* turns to where the left stick points, radians per second */
/* Makes the player faster into the direction of the left stick, by so much per frame and up to this speed. */
void PlayerBody_accelerate(PlayerBody *, f32 acceleration, f32 speed);
s32 PlayerBody_wantsHipDrop(PlayerBody *);                        /* L3 was pressed high enough above the ground: the player wants to drop */
f32 PlayerBody_getFlatSpeed(PlayerBody *);              /* speed along the ground, units per second */
Vector PlayerBody_getFlatDirection(PlayerBody *);       /* the direction of that speed, length 1 */
s32 PlayerBody_playsIdleMotion(PlayerBody *);           /* the player stands idle: the motion has "std" or "idl" in its name */
void PlayerBody_playStanding(PlayerBody *, s32 blendFrames);      /* the motion of standing */
/* The row of a gadget in the table gmechaconfig.exdb (config.h). */
const ExdbGMechaConfig *PlayerSettings_findMachine(PlayerSettings *, const char *gadget);

/* Voice and sounds of the player */
/* Dust and sound of the ground: steps, landing; 4: the strong one (the flyer lifts off, a dash begins, the hoop hits). */
void PlayerEffects_raiseDust(PlayerEffects *effects, s32 kind);
void PlayerEffects_blowWind(PlayerEffects *effects, f32 size);   /* "fx_pl_com_fly_hover": wind on the ground below the player */
void PlayerEffects_makeStep(PlayerEffects *effects, s32 kind);   /* dust and sound of a step; 0: at the foot whose turn it is */
void PlayerEffects_addSmoke(PlayerEffects *effects, f32 chance); /* with this chance "fx_com_SmokeTrail" at a random joint of the player */
/* The player has run into a wall: "fx_com_reflect1", a sound, and the picture shakes. */
void PlayerEffects_playReflect(PlayerEffects *effects, Vector point, Vector direction, f32 size);
void PlayerEffects_vibrate(PlayerEffects *effects, s32 pattern, f32 strength); /* vibration of the controller, probably; 8 is "tombo" */
void PlayerEffects_playSound(PlayerEffects *effects, const char *sound);
void PlayerEffects_playSoundAtBody(PlayerEffects *effects, const char *sound);
void PlayerEffects_say(PlayerEffects *effects, s32 line);
/* The two loops of a player: slot 0 or 1. */
void PlayerEffects_startLoopAt(PlayerEffects *effects, const char *sound, u128 place, s32 slot); /* starts one */
void PlayerEffects_moveLoop(PlayerEffects *effects, u128 place, s32 slot); /* moves it to another place */
void PlayerEffects_setLoopVolume(PlayerEffects *effects, s32 slot, f32 volume);
void PlayerEffects_setLoopPitch(PlayerEffects *effects, s32 slot, f32 speed); /* speed and pitch */
void PlayerEffects_stopLoop(PlayerEffects *effects, s32 slot);           /* stops it */
void PlayerEffects_sayWithEcho(PlayerEffects *effects, s32 line, s32 echoes, f32 seconds); /* each echo at half the volume */

/* Monkeys in reach */
s32 PlayerBody_findCatchTargets(PlayerBody *, const SearchCone &, s32 wanted, s32 kind); /* looks for up to `wanted`; false without any */
s32 PlayerBody_updateCatchTargets(PlayerBody *);                                /* drops those that are out of reach now; false if none is left */
Entity *AimTarget_getEntity(Target *);                                /* the object of the target, 0 if it is gone */
s32 AimList_indexOf(CatchList *, Entity *);                       /* its place in the list, or -1 */
void CatchList_giveResult(CatchList *, s32 result, s32);               /* tells all of them; 0: caught, 1: it got away */
f32 stage_getCatchScale(void);                                        /* size of the net in this boss stage: 1.4, 2 or 3 */
}

/* The same functions as in the player's own headers, with other types of the arguments. */
PlainMotionClip *playerMotion_make(PlainMotionClip *clip, const char *name, const PlainMotionPart *part) asm("playerMotion_make");
PlainMotionClip *playerMotion_makeWhole(PlainMotionClip *clip, const char *name) asm("playerMotion_makeWhole"); /* the whole motion */
MotionPlayer *MotionPlayer_queueMotion(MotionPlayer *, const PlainMotionClip *clip, s32 blendFrames, f32 rate) asm("MotionPlayer_queueMotion");
void PlayerBody_startPush(PlayerBody *, Vector direction, TweenCurve curve, f32 distance, f32 seconds) asm("PlayerBody_startPush");
void PlayerBody_holdChain(PlayerBody *, s32 part, s32 on) asm("PlayerBody_holdChain");
void PlayerBody_leaveGround(PlayerBody *, s32 airMode) asm("PlayerBody_leaveGround"); /* the player leaves the ground */

/* PlayerBody::targets as the list of the monkeys in reach. */
static inline CatchList *targetsOf(PlayerBody *body) { return (CatchList *)body->targets; }

/* StickInput: the right stick one frame before (0xA0), and whether it points more than 90 degrees away from where it pointed at
 * the last turn (0xD4). */
static inline Vector lastRightOf(const StickInput *sticks) { return (Vector)sticks->rightBefore; }
static inline bool rightTurned(const StickInput *sticks) { return sticks->rightTurned; }

/* How many such turns the right stick has made, one soon after the other: moved to and fro, or round and round. */
static inline s32 rightTurns(const StickInput *sticks) { return sticks->rightTurns; }

/* PlayerBody::sinceCatch: seconds since the last catch. Another one soon after it looks and sounds a little different; a new row
 * of swings begins as if there had been none. */
static inline f32 sinceCatch(const PlayerBody *body) { return body->sinceCatch; }
static inline void forgetCatch(PlayerBody *body) { body->sinceCatch = 9999.0f; }

/* Where the player is. */
static inline u128 placeOf(const PlayerBody *body)
{
    return body->position();
}

/* Puts the player to another place at once. */
static inline void setPlace(PlayerBody *body, u128 place)
{
    HOLD_TWEEN(body->mover.position.flat, Vector_withHeight(place, 0.0f));
    HOLD_TWEEN(body->mover.position.height, simd_getY(place));
}

/* The player still slides on from the last movement. */
static inline bool isSliding(const PlayerBody *body) { return body->slideSpeed != 0.0f; }

/* The motion that the player plays now. */
static inline MotionTrack *playedMotion(PlayerBody *body) { return PlayerBody_getMotion(body)->layers->current; }


#endif
