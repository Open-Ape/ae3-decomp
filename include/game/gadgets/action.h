#ifndef GAME_GADGETS_ACTION_H
#define GAME_GADGETS_ACTION_H

/*
 * What the player does with a gadget is a PlayerState (states.h). SwingAction and CatchAction are the two kinds from which the
 * gadgets and the weapons of the costumes derive their own states; both belong to the area player (0x0032593C, 0x0034C9A8). The
 * names NetLying, StandSwing, Getyou, ... are the original ones, all others are ours.
 *
 * The inner state is asked first: the inner one of a NetStanding is the NetCatch that plays the swing. A state that is over and
 * has nothing to follow returns PlayerDummy_create(), a state that does nothing; the state around it sees that and decides.
 */

#include "game/gadgets/player.h"

struct FollowCamera;     /* camera.h */

/* An object that changes the player's camera for as long as it exists: its constructor (0x0032143C) adds it to the camera
 * and its destructor takes it out. */
struct CameraHook {
    const char *camera;             /* 0x04: "Player" */
    s32 order;                      /* 0x08: its place among the others, probably */

    CameraHook(s32 place);
    virtual s32 virtual_00();
    virtual void virtual_04();
    virtual void virtual_08();
    virtual void virtual_0C();
    virtual ~CameraHook();                              /* 0x10, 0x14 */
    virtual void aim(FollowCamera *camera);     /* 0x18: every frame */
};

/* A sphere with which a gadget hits. */
struct HitSphere {
    u128 center;
    f32 radius;
};

struct HitTest;     /* gadget.h */
struct HitList;

/* The white trail that a gadget draws in the air. */
struct Trail {
    WorldPoint line[2];             /* the two ends of the gadget in this frame */
    u128 direction;
    u128 size;
    const char *effect;             /* 0x40: 0 for none */
    EffectNumber handle;
    bool started;                   /* 0x48 */
    f32 startFrame;                 /* 0x4C: of the motion */
    f32 duration;                   /* 0x50 */
    f32 width;                      /* 0x54 */

    inline Trail() NOT_INLINED;
    ~Trail();                       /* Trail_destruct */
};

/* Bits of Swing::flags. */
enum { SWING_LIES_AGAIN = 1, SWING_TURNS_WITH_STICK = 2 };

/* Swing::holdState: the stick is not held; the motion waits for it; the motion goes on. */
enum { HOLD_NONE, HOLD_WAITS, HOLD_GOES_ON };

/*
 * One swing with a gadget, from pushing the right stick to the next swing. All frames are frames of the player's motion, and
 * -1 means never. Swing_begin begins it, Swing_update updates it.
 */
struct Swing {
    PlayerBody *player;
    s32 holdState;                  /* 0x04: HOLD_NONE, ... */
    Trail trail;                    /* 0x10 */
    bool nextWanted;                /* 0x70: the stick was pushed again: another swing follows */
    bool nextBegins;                /* 0x71 */
    s32 nextAction;                 /* 0x74: what else may follow: StateRequestFlag */
    u8 flags;                       /* 0x78: SWING_LIES_AGAIN: at the end; SWING_TURNS_WITH_STICK: the player */
    u8 stickState;                  /* 0x79: 0 not pushed, 1 pushed, 2 let go */
    u128 direction;                 /* 0x80: of this swing */
    u128 nextDirection;             /* 0x90 */
    u128 lastStick;                 /* 0xA0 */
    s64 serial;                     /* 0xB0: the same for all hits of this swing */
    f32 cancelFrame;                /* 0xB8: from here on something else may follow */
    f32 time;                       /* 0xBC: seconds */
    f32 stickTurn;                  /* 0xC0: above 0 the stick is turned to one side, below 0 to the other */
    s32 hitsPerSwing;               /* 0xC4: goes into hitsLeft when a swing begins */
    s32 hitsLeft;                   /* 0xC8: the gadget hits as long as this is above 0; ClubHit::onHit counts it down */
    s32 turnUpdates, steadyUpdates; /* 0xCC: how long the stick has been turned, or held still */
    f32 fallTime;                   /* 0xD4 */
    s32 step;                       /* 0xD8: number of this swing in a row of them, from 0 */
    s32 unknown_DC;
    const u128 *trailLine;          /* 0xE0: the two ends of the trail; 0: hitPoints */
    f32 brake;                      /* 0xE4: how hard the player brakes at the start: 1 = 78 units per second each second */
    f32 turnSpeed;                  /* 0xE8: 0: the player does not turn into the direction of the swing */
    f32 nextFrame;                  /* 0xEC: from here on the stick asks for the next swing */
    f32 holdFrame, holdFromFrame;   /* 0xF0: the motion waits here while the stick is held */
    s32 holdUpdates;                /* 0xF8: the motion goes on when the stick is let go, but not before so many updates; 0: does
                                       not wait */
    f32 dustFrame;                  /* 0xFC: here the gadget raises dust from the ground */
    bool dustDone;                  /* 0x100 */
    f32 hitFrom, hitTo;             /* 0x104: between these frames the gadget hits */
    f32 power;                      /* 0x10C: what a hit costs the enemy (GadgetHit::power); 0 with the net */
    HitSphere *const *hitPoints;    /* 0x110: the two points between which the gadget hits */
    s32 voice;                      /* 0x114: line for PlayerEffects_say */
    const char *sound;              /* 0x118 */
    s32 noticeReach;                /* 0x11C: 1 to 4: in which reach around the player the monkeys are told of the swing
                                       (PlayerBody_warnMonkeys, sizes in swingWarning_getArea); 0: not */

    Swing(PlayerBody *owner);       /* Swing_construct */
} __attribute__((aligned(16)));

/* For Swing::holdFrame and holdFromFrame: the motion waits at a frame while the stick is held, from another frame on or (below 0)
 * from the same one. */
static inline void setHold(f32 &__restrict__ holdFrame, f32 &__restrict__ holdFromFrame, f32 frame, f32 from)
{
    holdFrame = frame;
    holdFromFrame = from < 0.0f ? frame : from;
}

/* The same for a swing.
 * matching device: restricted pointers make the two stores independent, so that the second one can come first. */
static inline void holdAt(Swing &swing, f32 frame, f32 from)
{
    f32 *__restrict__ holdFrame = &swing.holdFrame;
    f32 *__restrict__ holdFromFrame = &swing.holdFromFrame;
    *holdFrame = frame;
    *holdFromFrame = from < 0.0f ? frame : from;
}

/* How the player stands during a swing: 0 stands, 1 lies, 2 is in the air. */
struct Posture {
    s32 value;

    Posture(PlayerBody *body) { value = body->lying ? 1 : (PlayerBody_isInAir(body) ? 2 : 0); }
    operator s32() const { return value; }
};

struct SwingAction : PlayerState {
    PlayerState *(SwingAction::*phase)(); /* 0x2C */
    Swing swing;                    /* 0x40 */
    Posture posture;                /* 0x160 */
    s32 unknown_164;

    SwingAction(u128 name, PlayerBody *player);

    /* Between which frames of the motion the gadget hits, and what a hit costs the enemy. */
    void setHits(f32 from, f32 to, f32 power)
    {
        swing.hitFrom = from;
        swing.hitTo = to;
        swing.power = power;
    }

    void setTrail(const char *effect, f32 startFrame, f32 duration, f32 width)
    {
        swing.trail.started = false;
        swing.trail.effect = effect;
        swing.trail.startFrame = startFrame;
        swing.trail.duration = duration;
        swing.trail.width = width;
    }

    virtual ~SwingAction();
    virtual void preDraw() { drawTrail(); }
    virtual PlayerState *update() { return (this->*phase)(); }
    /* 0x14: a swing begins, also the second and third one in a row */
    virtual void beginSwing() {}
    /* 0x18: every frame while there is no inner state */
    virtual PlayerState *updateSwing() { return 0; }
    /* 0x1C: the player has come down to the ground during a swing in the air. 0: stand */
    virtual PlayerState *land() { return 0; }

    PlayerState *begin();               /* the first phase */
    PlayerState *run();                 /* the second one, to the end */
    void drawTrail();
    PlayerState *checkGround();
    PlayerState *checkLanding();
    s32 wantsNext();                    /* the player asks for another attack */
};

/* How a monkey is caught: the motion of the player. */
enum CatchKind {
    CATCH_SWING = 2,        /* net_s_swing: standing */
    CATCH_SWING_3 = 3,
    CATCH_BEHIND_4 = 4,     /* 4 to 7: the monkey is behind the player, who turns round first */
    CATCH_BEHIND_5 = 5,
    CATCH_BEHIND_6 = 6,
    CATCH_BEHIND_7 = 7,
    CATCH_LEFT_DOWN = 8,    /* net_s_ldown */
    CATCH_LEFT_UP = 9,      /* net_s_lup */
    CATCH_RIGHT_DOWN = 10,  /* net_s_rdown */
    CATCH_RIGHT_UP = 11,    /* net_s_rup */
    CATCH_LYING = 12,       /* clb_s_lie: lying on the ground */
    CATCH_AIR = 13,         /* jp1_s_net: in the air, 14 to the left, 15 to the right */
    CATCH_AIR_LEFT = 14,
    CATCH_AIR_RIGHT = 15,
    CATCH_16 = 16,          /* 16 and 17: from two special attacks (PlayerSomersault_leap, PlayerHipDrop_begin) */
    CATCH_17 = 17
};

/* What CatchAction::updateApproach says. */
enum Approach {
    APPROACH_GOES_ON = 0,
    APPROACH_AGAIN = 1,
    APPROACH_SUCCESS = 2,
    APPROACH_STRIKE = 3,    /* there is something to catch */
    APPROACH_FAILURE = 4,
    APPROACH_MAY_LEAVE = 5, /* goes on, but in its last fifth the player can already do something else (0x0034D294) */
    APPROACH_OVER = 6       /* nothing caught */
};

/* What CatchAction::updateStrike says. */
enum Strike {
    STRIKE_GOES_ON = 0,
    STRIKE_ESCAPED = 1,     /* the monkey gets away; the next one, or the failure */
    STRIKE_CAUGHT = 2,      /* the next one, or the success */
    STRIKE_OVER = 3
};

enum CatchRank {
    RANK_LARGEST = 0x7FFFFFFF,  /* the enum is a whole word */
    RANK_NORMAL = 0,
    RANK_ONE_LEFT = 1,      /* one more monkey is left in the stage */
    RANK_LAST = 2,          /* it was the last one */
    RANK_ESCAPES = 3        /* the monkey will break free, and that is shown like the catch of the last one */
};

/* What a catch looks like: the camera, the swing and where the player stands. Offsets are those in CatchAction. */
struct CatchScene {
    u128 targetPosition;            /* 0x30: of the monkey, every frame */
    u128 away;                      /* 0x40: along the ground, length 1 */
    s32 unknown_50;
    f32 cameraYaw;                  /* 0x54: in addition to where the camera looks */
    f32 cameraTurn;                 /* 0x58: 1 or -1: the side to which the camera flies */
    f32 cameraRoll;                 /* 0x5C */
    f32 cameraDistance;             /* 0x60 */
    f32 cameraLift;                 /* 0x64: how far above the middle */
    f32 unknown_68;
    s32 unknown_6C;
    f32 unknown_70;
    f32 time;                       /* 0x74: seconds since the release or the failure began */
    f32 motionRate;                 /* 0x78: speed of the swing */
    f32 slowFrom, slowTo;           /* 0x7C: between these frames of the motion it runs at slowRate */
    f32 slowRate;                   /* 0x84 */
    f32 decideFrame;                /* 0x88: here it is decided whether the monkey is caught */
    f32 leanDegrees;                /* 0x8C: how far the player bends over */
    f32 caughtFrame;                /* 0x90: the motion jumps to this frame when it is */
    f32 standDistance;              /* 0x94: how far from the monkey the player is drawn */
    f32 standDegrees;               /* 0x98: and from which side; 0: from where the player looks */
    f32 unknown_9C;                 /* 0x9C: in the release the motion starts slowly for so many seconds */
    u8 unknown_A0[0x14];
    f32 unknown_B4, unknown_B8;     /* 0xB4: 0.93 in the landing of the hero */
    u8 unknown_BC[4];
    const char *unknown_C0;         /* 0xC0: name of an effect */
    u8 unknown_C4[0xC];
    s128 standOffset;               /* 0xD0 */
    Tween slide;                    /* 0xE0: from the player's place (0) to the monkey (1) */
    Tween light;                    /* 0xF8: brightness of the picture, 128 is normal */
    u8 unknown_110[0x18];
    Tween blur;                     /* 0x128 */
} __attribute__((aligned(16)));

/*
 * A swing that catches monkeys ("Getyou"), from the first frame until the player stands again:
 *
 *   approach   the motion runs until the gadget reaches its target
 *   strike     the player is drawn to the monkey; can it be held?
 *   success    the picture stops, the camera flies around the player
 *   release    the monkey is sent off, the player lands
 *   failure    in place of success and release: the monkey gets away
 */
struct CatchAction : PlayerState {
    CatchScene scene;               /* 0x30 */
    PlayerState *(CatchAction::*phase)(); /* 0x140 */
    s32 playerAction;               /* 0x148: PlayerBody::action before the swing */
    Matrix *hold;                   /* 0x14C: where the caught monkey hangs */
    bool stageStopped;              /* 0x150 */
    u8 unknown_151[0x2C];
    u8 shoves;                      /* 0x17D: the release has the effect "pl_shove" */
    CatchRank rank;                 /* 0x180 */
    u8 cameraHook[0x10];            /* 0x184: calls the three functions for the camera */

    CatchAction(PlayerBody *player);
    CatchRank getRank() const { return rank; }
    virtual ~CatchAction();
    virtual void preDraw();
    virtual PlayerState *update();
    virtual void beginApproach();   /* 0x14 */
    virtual s32 updateApproach();                               /* 0x18: returns Approach */
    virtual void beginStrike();     /* 0x1C */
    virtual s32 updateStrike();                                 /* 0x20: returns Strike */
    virtual void beginSuccess();    /* 0x24 */
    /* 0x28: every frame; stage counts from 0 to 3, left falls from 1 to 0 */
    virtual void updateSuccess(s32 stage, f32 left);
    virtual void aimSuccess(FollowCamera *camera);              /* 0x2C */
    virtual void beginRelease();                                /* 0x30 */
    virtual PlayerState *updateRelease();                       /* 0x34 */
    virtual void aimRelease(FollowCamera *camera);              /* 0x38 */
    virtual void beginFailure();                                /* 0x3C */
    virtual PlayerState *updateFailure();                       /* 0x40 */
    virtual void aimFailure(FollowCamera *camera);              /* 0x44 */
};

extern "C" {
extern HitList *D_00697CF8;
void HitList_add(HitList *, HitTest *);           /* adds one */
void HitList_deleteAll(HitList *);                      /* deletes all hits */
extern s64 D_006A2F28;                              /* the serial for the next GadgetHit */
PlayerState *PlayerHipDrop_create(PlayerBody *);           /* "HipDrop": down to the ground at once */
PlayerState *PlayerDummy_create();                  /* a state that does nothing: this one is over */
/* The player wants to swing: the right stick was pushed just now, or is pushed in the first 0.15 seconds of this swing. */
s32 SwingAction_wantsNext(SwingAction *);
void CatchAction_leanRandomly(CatchAction *);                  /* bends the player a little to a random side */
void CatchAction_beginPull(CatchAction *);                  /* begins to draw the player to the monkey */
void CatchAction_pullToMonkey(CatchAction *);                  /* draws the player closer */
void CatchAction_setCameraDistance(CatchAction *, FollowCamera *);   /* distance and height of the camera; over a wall if there is one */
s32 CatchAction_breaksFree(CatchAction *);                   /* the monkey cannot be held */
}

/* A new number for hits: with it the same enemy can be hit once more. */
static inline s64 newSerial()
{
    s64 number = D_006A2F28++;
    return number;
}

#endif
