#ifndef GAME_PLAYER_PLAYER_BODY_H
#define GAME_PLAYER_PLAYER_BODY_H

/*
 * PlayerBody: everything about the player that stays the same object while his states come and go: where he is and how fast
 * he goes (Mover), what is under him, his model, what the controller says, what he looks at, his counters.
 *
 * The states (states.h) write into it what they want: a speed, a motion, flags for what is allowed. Once per frame the body is
 * moved from that: beginUpdate reads the controller, the state decides, then the collision with walls, ground and ledges
 * may ask for another state, and endUpdate moves the position.
 *
 * Offsets are the same in all versions.
 */

#include "game/player/vectors.h"
#include "game/player/mover.h"
#include "game/player/model.h"
#include "game/player/settings.h"
#include "game/entity.h"

struct Player;
struct PlayerBody;
struct PlayerState;
struct PlayerCostume;

/* What the player is doing, for everybody who asks (PlayerInterface_getAction). The numbers are sorted by how easily monkeys
 * notice it: PlayerInterface_getVisibility makes ten steps out of them. Not all numbers are known. */
enum PlayerAction {
    ACTION_HIDE = 1,        /* lies flat with the arms over the head ("hid_s_01") */
    ACTION_LIE = 7,         /* "lie_?_std", also while shooting from there */
    ACTION_FLOAT = 8,       /* in the water */
    ACTION_CRAWL = 10,      /* "crp_?" */
    ACTION_SWIM = 11,
    ACTION_HANG = 12,       /* at a ledge ("hng_s_swing") */
    ACTION_STAND = 14,      /* "std_?_01"; the phone only rings when he stands */
    ACTION_DIE = 15,
    ACTION_SNEAK = 17,      /* walks slowly ("swk_?") */
    ACTION_PUSH = 18,
    ACTION_PERFORM = 19,    /* special moves of costumes, the end of a stage, DebugMove */
    ACTION_START_RUN = 21,  /* "run_?_start" */
    ACTION_RUN = 22,        /* "run_?" */
    ACTION_CLIMB = 23,      /* at a bar */
    ACTION_PULL_UP = 24,    /* from a ledge ("hng_s_up") */
    ACTION_HURT = 26,       /* a strong hit throws him back, or something falls on him */
    ACTION_HURT_IN_AIR = 27, /* a hit throws him up */
    ACTION_HELD = 28,       /* an enemy holds him */
    ACTION_GETYOU = 31,     /* the pose with a caught monkey */
    ACTION_ATTACK = 32,     /* a swing on the ground; also when he comes down after a somersault */
    ACTION_JUMP = 34,       /* also falls */
    ACTION_HIP_DROP = 35,
    ACTION_FLY = 36,        /* with the Sky Flyer */
    ACTION_PRICKED = 37,    /* the ground hurts him: he jumps up */
    ACTION_SLIP_DOWN = 38,  /* slides down a slope */
    ACTION_RIDE = 41,       /* in a vehicle */
    ACTION_DRESS = 43       /* changes the costume */
};

/* How the player left the ground (PlayerBody_leaveGround). */
enum PlayerAir {
    AIR_NONE = 0,           /* he stands on something */
    AIR_TAKE_OFF = 1,       /* bends the knees before a jump */
    AIR_JUMP = 2,
    AIR_SECOND_JUMP = 3,
    AIR_FALL = 4,
    AIR_STEP_DOWN = 5,      /* just went over an edge; still counts as on the ground */
    AIR_HIP_DROP = 6,
    AIR_SOMERSAULT = 7,
    AIR_DRESS = 8,          /* floats while he puts a costume on or off */
    AIR_THROWN = 9,         /* by a strong hit, or when he dies */
    AIR_BOUNCE = 10,        /* the small jump after he has come down from it */
    AIR_SPRING = 11,        /* up from ground that hurts */
    AIR_HURT = 12,          /* a small hit has thrown him up, or he has slipped */
    AIR_FLYER = 13          /* the Sky Flyer */
};

/* What a state allows, or what the body leaves out while it lasts (PlayerBody::stateFlags). */
enum PlayerStateFlag {
    STATE_NO_TOUCH = 0x0001,        /* touches no objects (PlayerBody_touchObjects) */
    STATE_NO_GROUND = 0x0002,       /* no test of the ground and the ceiling */
    STATE_NO_WALLS = 0x0004,        /* no test of the walls */
    STATE_NO_KEEP_OFF = 0x0008,     /* other objects do not push him away */
    STATE_NO_LEDGE = 0x0010,        /* does not catch hold of ledges */
    STATE_NO_FALL = 0x0020,         /* does not begin to fall over an edge */
    STATE_KEEPS_LANDING = 0x0040,   /* landing does not end the state */
    STATE_STAYS_ON_GROUND = 0x0080, /* goes back to the last ground instead of falling */
    STATE_NO_HOLD = 0x0100,         /* cannot be hit, and enemies cannot take hold of him */
    STATE_KEEPS_GADGET = 0x0200,    /* the four buttons do not change the gadget */
    STATE_ENDS_WITH_GADGET = 0x0400, /* another gadget ends the state */
    STATE_NO_QUICK_SELECT = 0x0800, /* the quick select does not open */
    STATE_NO_GADGET = 0x1000,       /* the gadget in his hand does nothing */
    STATE_UNKNOWN_2000 = 0x2000,    /* a hip drop clears it each time the attack gets a new number */
    STATE_KEEPS_COSTUME = 0x4000,   /* the time of the costume does not run out */
    STATE_NO_CATCH = 0x8000         /* cannot be caught by a net */
};

/* What the tests of the ground and the walls found in this frame (PlayerBody::groundEvents). */
enum GroundEvent {
    GROUND_LANDED = 0x01,
    GROUND_LOST = 0x02,             /* nothing under him any more */
    GROUND_LEDGE = 0x04,            /* a ledge to hold on to; it is in ground.origin */
    GROUND_WALL = 0x08,
    GROUND_CEILING = 0x10
};

/* The points of the player that others ask for, as matrices (PlayerBody::joints). */
enum PlayerJoint {
    JOINT_ROOT,             /* the matrix of the model */
    JOINT_GROUND,           /* the same on the ground below him */
    JOINT_HEAD,             /* "jnt_head" */
    JOINT_CHEST,            /* "jnt_spin2" */
    JOINT_BACK,             /* the same turned to the back */
    JOINT_WAIST,            /* "jnt_pelvis" */
    JOINT_LEFT_GRIP,        /* "loc_handL", moved to where a gadget is held */
    JOINT_LEFT_HAND,
    JOINT_RIGHT_HAND,       /* "loc_handR" */
    JOINT_LEFT_FOOT,        /* "jnt_footL2" */
    JOINT_RIGHT_FOOT,       /* "jnt_footR2" */
    JOINT_COUNT
};

/* Questions about the controller for PlayerBody_hasInput. */
enum PlayerInput {
    INPUT_NOTHING = 0,          /* no stick, no button */
    INPUT_MOVE = 2,             /* the left stick */
    INPUT_AIM = 4,              /* the right stick, which swings the gadget */
    INPUT_SWING = 5,            /* the right stick was tilted within the last 5 frames */
    INPUT_JUMP = 8,             /* R1 or R2 within the last 4 frames */
    INPUT_JUMP_HELD = 9,
    INPUT_LIE_PRESSED = 10,     /* L3 */
    INPUT_LIE = 11,             /* L3 within the last 4 frames */
    INPUT_HIDE = 12,            /* R3 held */
    INPUT_GADGET = 14,          /* one of the four gadget buttons within the last 8 frames */
    INPUT_CIRCLE = 15,          /* the same for each of them */
    INPUT_CROSS = 16,
    INPUT_SQUARE = 17,
    INPUT_TRIANGLE = 18,
    INPUT_CAMERA_PRESSED = 25,  /* L1 */
    INPUT_DEBUG_MOVE = 30       /* R1 and R2 of the second controller, or together with L1 */
};

/* The model of the player with his hair and clothes. */

/* The face: which eyes and which mouth are shown (0x00332428, 0x00332444). */
struct PlayerFace {
    void *model;
    s32 mood;               /* 0x04: what is shown now */
    s32 wantedMood;         /* 0x08 */
    s32 blinkFrames;        /* 0x0C: until the next step of blinking */
    s32 blinkStep;          /* 0x10: 0 to 5 */
};

/* The ground under the player, from the test in this frame or, while he is in the air, from below him. */
struct GroundContact {
    u128 point;             /* 0x00 */
    u128 origin;            /* 0x10: where he stood last; or the ledge he can hold on to */
    u128 normal;            /* 0x20 */
    f32 distance;           /* 0x30: his height above it */
    s32 attribute;          /* 0x34: what kind of surface; 0 in the air, 4 is slippery */
    s32 lastAttribute;      /* 0x38: in the frame before */
    const simd::Octaword *material; /* 0x3C: the name in wallattr.exdb, for the sound of the steps */
    struct LiquidArea *liquid; /* 0x40: water, or something that hurts, at this place */
    f32 liquidHeight;       /* 0x44: its surface */
};

/* What kind of liquid a place has. The names of 2, 3 and 4 follow from the sounds and effects when he is hurt (PlayerEffects_playHurt). */
enum LiquidKind {
    LIQUID_DEEP_FALL = 0,   /* no liquid: he falls out of the stage here */
    LIQUID_WATER = 1,       /* he swims */
    LIQUID_HOT_WATER = 2,
    LIQUID_ICE_WATER = 3,   /* he swims, and it hurts */
    LIQUID_LAVA = 4,
    LIQUID_5 = 5            /* hurts like an ordinary hit */
};

/* How it hurts him (GroundContact_getHarm). */
enum LiquidHarm {
    HARM_NONE = 0,
    HARM_PLAIN = 1,         /* LIQUID_5 */
    HARM_LAVA = 2,          /* "fx_com_Burn", "COM2_PC_Damage_Fire" */
    HARM_HOT_WATER = 3,     /* the same sound and a splash */
    HARM_ICE_WATER = 4      /* "COM2_PC_Damage_Ice" */
};

struct LiquidArea {
    s32 kind;               /* LiquidKind */
    f32 height;             /* of the surface */
};

/* Which step the feet make (PlayerEffects_makeStep): sound and dust for the ground under him. */
enum StepKind {
    STEP_JUMP = 2,
    STEP_LAND = 3,
    STEP_SHOCK = 4
};

/* The last hit he got (PlayerBody_takeHit). The costume decides once per frame what follows. */
struct HitRecord {
    Entity *source;         /* 0x00: who hit him, 0: nobody in particular */
    Hit hit;                /* 0x10 */
    s32 answer;             /* 0x60: 1: he is hurt; Entity::onHit returns it, and nothing else can hit him until he reacts */
    Vec direction;          /* 0x70: of the hit, of length 1; -facing without a source */
};                          /* 0x80 */

/* Steps, voices and effects around the player (0x00347E48 to 0x00349F80). */
struct PlayerEffects {
    PlayerBody *body;
    u8 pad04[0x30 - 0x04];
    f32 slideTime;          /* 0x30 */
};

/* A gadget that lies on the ground after a monkey has knocked it out of his hand. */
struct DroppedItem {
    virtual ~DroppedItem();
};

/* The two gadgets that can lie there, by droppedGadget_getSlot; 0 if he has them. */
struct DroppedGadgets {
    DroppedItem *items[2];

    DroppedItem *&operator[](s32 slot) { return items[slot]; }
};

/* The monkeys and objects that a gadget has in its reach. */
struct TargetList {
    void **methods;
    void **items;           /* 0x04 */
    s32 count;
    u8 pad0C[0x14 - 0x0C];
    PlayerBody *owner;      /* 0x14 */
    s32 kind;               /* 0x18 */
    s32 current;            /* 0x1C */
};

/* The sticks of a controller, already turned into the directions of the picture (stickInputs, both controllers). */
struct StickInput {
    u8 pad00[0x20];
    u128 left;              /* 0x20: x to the right, z to the front, up to 1.0 */
    u128 leftBefore;        /* 0x30: one frame before */
    u128 leftDirection;     /* 0x40: the same in the world: turned with the camera, length 1 */
    u128 leftHeld;          /* 0x50: where it pointed at the last change; the next one comes when it is 90 degrees away from there */
    f32 leftLength;         /* 0x60: how far it is pushed: 0.0 to 1.0 */
    bool leftTurned;        /* 0x64: such a change in this frame, while it was pushed */
    bool leftSettled;       /* 0x65: no change for half a second */
    s32 leftTurns;          /* 0x68: how many in a row: spinning the stick */
    s32 leftClockwise;      /* 0x6C */
    f32 leftTime;           /* 0x70: seconds until the turns count from 0 again, 0.5 at each change */
    bool leftChanged;       /* 0x74: a change in this frame, also from the middle and back to it */
    s32 leftChanges;        /* 0x78 */
    u8 pad7C[0x14];
    u128 right;             /* 0x90: the same for the right stick */
    u128 rightBefore;       /* 0xA0 */
    u128 rightDirection;    /* 0xB0 */
    u128 rightHeld;         /* 0xC0 */
    f32 rightLength;        /* 0xD0 */
    bool rightTurned;       /* 0xD4 */
    bool rightSettled;      /* 0xD5 */
    s32 rightTurns;         /* 0xD8 */
    s32 rightClockwise;     /* 0xDC */
    f32 rightTime;          /* 0xE0 */
    bool rightChanged;      /* 0xE4 */
    s32 rightChanges;       /* 0xE8 */
    u8 padEC[4];
};

/* The last eight objects he looked at. The low half of their addresses is enough to know them again. */
struct SeenObjects {
    u16 ids[8];             /* 0x7131: empty */
    s32 next;
};

struct PlayerBody {
    Player *player;             /* 0x000 */
    PlayerCostume *costume;     /* 0x004 */
    u8 pad008[8];
    Mover mover;                /* 0x010 */
    u8 pad2E0[4];
    PlayerModel *model;         /* 0x2E4 */
    PlayerFace face;            /* 0x2E8 */
    u8 pad2FC[4];
    GroundContact ground;       /* 0x300 */
    HitRecord lastHit;          /* 0x350 */
    PlayerEffects effects;      /* 0x3D0 */
    DroppedGadgets droppedGadgets; /* 0x404 */
    TargetList *targets;        /* 0x40C */
    s32 musicState;             /* 0x410: the music of the costume: what runs, */
    s32 musicRequest;           /* 0x414: what is wanted (0: nothing) */
    s32 musicCostume;           /* 0x418: and for which costume */
    StickInput *sticks;         /* 0x41C: of the first controller */
    StickInput *debugSticks;    /* 0x420: the same; only DebugMove uses this one */
    s32 unknown_424;            /* 0x424 to 0x438: turns of the stick (ButtonPair_update) */
    s32 unknown_428, unknown_42C, unknown_430, unknown_434;
    bool unknown_438;
    u8 pad439[3];
    bool gadgetShown;           /* 0x43C: the gadget in the hand; not while he hides or hangs */
    u8 pad43D[3];
    s32 buttonFrames[4];        /* 0x440: circle, cross, square, triangle: 8 when pressed, then down to 0 */
    s32 aimFrames;              /* 0x450: for how many frames the right stick is pushed more than half */
    s32 lieFrames;              /* 0x454: L3: 4 while it is held, then down to 0 */
    s32 lieReleasedFrames;      /* 0x458: frames since it was let go */
    f32 age;                    /* 0x45C: seconds since the player was made */
    f32 frameTime;              /* 0x460: seconds of one frame */
    f32 frameRate;              /* 0x464 */
    s32 somersaultFrames;       /* 0x468 */
    f32 noInputTime;            /* 0x46C: seconds without a button and a stick */
    s32 stageFlags;             /* 0x470: what kind of stage this is (PlayerBody_readStageFlags) */
    u8 groundEvents;            /* 0x474: GroundEvent */
    u8 hitEvents;               /* 0x475: what his own attacks did in this frame (PlayerBody_reportHit) */
    bool warping;               /* 0x476: he is not there yet */
    bool visible;               /* 0x477 */
    bool letGo;                 /* 0x478: in the air after a rope, a bar or a ledge; until he lands */
    u8 noJump;                  /* 0x479: for this frame; the radar and the slingshot set it */
    bool noScope;               /* 0x47A: the same for the view through the scope */
    bool stageCleared;          /* 0x47B */
    bool catchPose;             /* 0x47C */
    u8 controlled;              /* 0x47D: a demo or another object has taken the controls away */
    bool onRope;                /* 0x47E */
    bool carried;               /* 0x47F: something under him moved him in this frame */
    s32 hiddenFrames;           /* 0x480 */
    s32 visibilityFrames;       /* 0x484: while greater than 0, visibility counts and not the action */
    s32 visibility;             /* 0x488 */
    s32 stateFlags;             /* 0x48C: PlayerStateFlag */
    AxisMatrix joints[JOINT_COUNT]; /* 0x490: PlayerJoint */
    u128 modelOrigin;           /* 0x750 */
    u8 pad760[0x10];
    u128 hangOffset;            /* 0x770: from his position to the ledge he holds on to */
    u128 carriedBy;             /* 0x780: how far something moved him in this frame */
    u128 movement;              /* 0x790: how far he wants to go in this frame */
    u128 wallNormal;            /* 0x7A0 */
    u128 lastPosition;          /* 0x7B0: at the start of the frame */
    f32 slideSpeed;             /* 0x7C0 */
    f32 slideBrake;             /* 0x7C4 */
    s32 leanFrames;             /* 0x7C8: until he stands upright again after a curve */
    f32 leanTime;               /* 0x7CC */
    s32 hitStopFrames;          /* 0x7D0: everything stands still for a moment after a strong hit */
    Tween hitStop;              /* 0x7D4 */
    Tween push;                 /* 0x7EC: he is thrown back: how far until now, in units */
    u8 pad804[0xC];
    u128 pushDirection;         /* 0x810 */
    s32 slowFrames;             /* 0x820: slow motion: for so many frames */
    s32 slowEvery;              /* 0x824: only every so many frames count */
    s32 slowCount;              /* 0x828 */
    s32 jumpFrames;             /* 0x82C: R1 or R2: 4 when pressed, then down to 0 */
    s32 untouchableFrames;      /* 0x830: he blinks and cannot be hurt */
    f32 noHoldTime;             /* 0x834: seconds until he can hold on to a bar, a hanger or a rope again */
    f32 unknown_838;            /* 0x838: seconds; changing the costume waits until it is 0.2, the radar until 0.25 */
    f32 sinceCatch;             /* 0x83C: seconds since the last catch; 9999: that one does not count any more */
    PlayerAction action;        /* 0x840 */
    s32 stepPhase;              /* 0x844: which foot is in front, from the frame of the run motion */
    s32 hold;                   /* 0x848: how he holds his gadget: 0, 1 or 2, "s", "w" or "h" in the names of motions */
    PlayerAir air;              /* 0x84C */
    bool lying;                 /* 0x850 */
    bool swimming;              /* 0x851 */
    u8 pad852[0xE];
    u128 takeOffPosition;       /* 0x860: where and in which direction he left the ground */
    u128 takeOffFacing;         /* 0x870 */
    u128 fallPosition;          /* 0x880: where the last part of the way down began: decides about the damage */
    f32 airTurnSpeed;           /* 0x890: radians per second */
    f32 secondJumpTime;         /* 0x894: seconds since the second jump */
    f32 runTime;                /* 0x898: seconds he has been running; a longer run gives a wider jump */
    s32 stepFrames;             /* 0x89C: frames against a low step */
    SeenObjects seen;           /* 0x8A0 */
    f32 nothingToSeeTime;       /* 0x8B4 */
    s32 lookParts;              /* 0x8B8: what follows his eyes: 1 the head, 2 the upper body too */
    f32 lookHoldTime;           /* 0x8BC */
    f32 lookSpeed;              /* 0x8C0 */
    f32 lookTime;               /* 0x8C4 */
    f32 lookDistance;           /* 0x8C8 */
    u8 pad8CC[4];
    u128 lookPoint;             /* 0x8D0 */
    u128 hitPoint, hitNormal;   /* 0x8E0: where his attack hit */
    u128 dragPoint;             /* 0x900: the object that he moves is here */
    bool dragging;              /* 0x910 */
    u8 gliding;                 /* 0x911: with the Sky Flyer, until he lands */
    u8 pad912[2];
    f32 unknown_914;            /* 0x914: seconds, down to 0; 0.2 after he has taken another gadget */
    f32 cameraShiftFrames;      /* 0x918 */
    u8 pad91C[4];
    u128 cameraShift;           /* 0x920: the camera looks past him by this; fades when the frames are over */
    u128 cameraPoint;           /* 0x930: and to this point, */
    Tween cameraPointPart;      /* 0x940: by this part */
    u8 pad958[8];

    PlayerBody(Player *player, u128 position, u128 facing);
    ~PlayerBody() throw();

    u128 position() const { return withY(mover.position.flat.value, mover.position.height.value); }

    /* The speed at once instead of a glide: along the ground, and upwards. */
    void setFlatSpeed(u128 speed)
    {
        mover.velocity.flat.value = speed;
        mover.velocity.flat.end = speed;
        mover.velocity.flat.start = speed;
        mover.velocity.flat.duration = 0.0f;
        mover.velocity.flat.time = 0.0f;
    }
    void setRiseSpeed(f32 speed)
    {
        mover.velocity.height.value = speed;
        mover.velocity.height.end = speed;
        mover.velocity.height.start = speed;
        mover.velocity.height.duration = 0.0f;
        mover.velocity.height.time = 0.0f;
    }
    /* The place at once: x and z, and the height. */
    void setFlatPosition(u128 position)
    {
        mover.position.flat.value = position;
        mover.position.flat.end = position;
        mover.position.flat.start = position;
        mover.position.flat.duration = 0.0f;
        mover.position.flat.time = 0.0f;
    }
    void setHeight(f32 height)
    {
        mover.position.height.value = height;
        mover.position.height.end = height;
        mover.position.height.start = height;
        mover.position.height.duration = 0.0f;
        mover.position.height.time = 0.0f;
    }
    /* The angle at once. */
    void setFacingAngle(f32 angle)
    {
        mover.facingAngle.value = angle;
        mover.facingAngle.end = angle;
        mover.facingAngle.start = angle;
        mover.facingAngle.duration = 0.0f;
        mover.facingAngle.time = 0.0f;
    }
    /* Ends turning where he looks now. */
    void stopTurning()
    {
        f32 angle = mover.facingAngle.value;
        mover.facingAngle.end = angle;
        mover.facingAngle.start = angle;
        mover.facingAngle.duration = 0.0f;
        mover.facingAngle.time = 0.0f;
    }

    ModelMotion *motion() const { return model->node->motion; }
    PlayerAir getAir() const { return air; }
    bool isDead() const { return action == ACTION_DIE; }
};                              /* 0x960 */

extern "C" {
extern f32 game_pictureTime;           /* seconds of one frame: 1 / 59.94 */
extern f32 game_pictureRate;           /* frames of one second */
extern s32 game_buildKind;           /* not 0: a second controller is there for testing */
extern StickInput stickInputs[2]; /* the sticks of both controllers */

void PlayerBody_construct(PlayerBody *self, Player *player, u128 position, u128 facing);
void PlayerBody_destruct(PlayerBody *self);
void PlayerBody_resetEffects(PlayerBody *self);
void PlayerBody_preDraw(PlayerBody *self);
void PlayerBody_interact(PlayerBody *self);
void PlayerBody_beginUpdate(PlayerBody *self);
void PlayerBody_endUpdate(PlayerBody *self);
s32 PlayerBody_getPosture(PlayerBody *self);
s32 PlayerBody_isInAir(PlayerBody *self);
void PlayerBody_setControlled(PlayerBody *self, s32 on, const AxisMatrix *place);
s32 PlayerBody_hasInput(PlayerBody *self, s32 input);
void PlayerBody_showGadget(PlayerBody *self);
void PlayerBody_hideGadget(PlayerBody *self);
s32 droppedGadget_getSlot(s32 gadget);
s32 droppedGadget_getGadget(s32 slot);
bool PlayerBody_dropGadget(PlayerBody *self, s32 gadget, u128 position, s32 atOnce);
void PlayerBody_setHold(PlayerBody *self, s32 hold);
void PlayerBody_readInput(PlayerBody *self);
DroppedItem *PlayerBody_createDroppedGadget(PlayerBody *self, s32 gadget);
bool PlayerBody_loseDroppedGadget(PlayerBody *self, s32 slot);
void PlayerBody_resetMotions(PlayerBody *self);
ModelMotion *PlayerBody_getMotion(PlayerBody *self);
f32 PlayerBody_getMotionFrame(PlayerBody *self);
s32 PlayerBody_isMotionOver(PlayerBody *self);
AxisMatrix *PlayerBody_getModelMatrix(PlayerBody *self);
s32 PlayerBody_skipsFrame(PlayerBody *self);
void PlayerBody_startHitStop(PlayerBody *self, s32 frames);
void PlayerBody_setUntouchable(PlayerBody *self, f32 seconds);         /* he blinks and cannot be hurt; 0 ends it */
void PlayerBody_startSlide(PlayerBody *self, f32 brake);
void PlayerBody_lean(PlayerBody *self, f32 angle, f32 duration, f32 height, f32 returnTime);
void PlayerBody_heal(PlayerBody *self, f32 energy);
void playerDebug_draw();
void PlayerBody_carry(PlayerBody *self, const void *matrix, s32 mode);
void PlayerBody_touchObjects(PlayerBody *self);
void PlayerBody_resetAir(PlayerBody *self);                           /* he stands: the counters of the air begin again */
void PlayerBody_holdChain(PlayerBody *self, s32 slot, bool on);       /* hair or clothes do not swing */
f32 PlayerBody_getRightLength(PlayerBody *self);

/* What is under him (original file player/ground_contact) */
s32 GroundContact_isInWater(GroundContact *self);
s32 GroundContact_getHarm(GroundContact *self);                       /* LiquidHarm */

/* In the air and on the ground */
void PlayerBody_slowDown(PlayerBody *self, f32 factor);
void PlayerBody_leaveGround(PlayerBody *self, PlayerAir air);
void PlayerBody_closeGadgetSelect(PlayerBody *self);
void PlayerBody_moveInAir(PlayerBody *self);
void PlayerBody_accelerate(PlayerBody *self, f32 accel, f32 limit);
void PlayerBody_turnToLeft(PlayerBody *self, f32 speed);
void PlayerBody_startPush(PlayerBody *self, u128 direction, TweenCurve curve, f32 distance, f32 seconds);   /* moves him so far; below 0: against the direction */
s32 PlayerBody_isJump(PlayerBody *self, PlayerAir air);
s32 PlayerBody_canJumpAgain(PlayerBody *self);
f32 PlayerBody_getLeftLength(PlayerBody *self);
u128 PlayerBody_getLeftDirection(PlayerBody *self);

/* Sounds and effects (original file player/player_effects) */
void PlayerEffects_makeStep(PlayerEffects *effects, s32 step);               /* StepKind */
void PlayerEffects_raiseDust(PlayerEffects *effects, s32 step);               /* only the dust of it */
void PlayerEffects_playAirJump(PlayerEffects *effects, f32 height);             /* a puff of air */
void PlayerEffects_say(PlayerEffects *effects, s32 line);               /* his voice */
void PlayerEffects_playSoundAtBody(PlayerEffects *effects, const char *sound);
void PlayerEffects_vibrate(PlayerEffects *effects, s32 kind, f32 strength); /* the controller shakes */
void PlayerEffects_playSound(PlayerEffects *effects, const char *sound);      /* the same without a place in the stage */
void PlayerEffects_playSoundAtBodyWithVolume(PlayerEffects *effects, const char *sound, f32 volume);
void PlayerEffects_addSmoke(PlayerEffects *effects, f32 chance);             /* leaves fly up, or dust */
void screenGhost_start(f32, f32);                                       /* flashes of the picture */
void cameraPunch_start(f32, f32, f32);
void screenDarkness_start(f32, f32);
void cameras_shake(f32 strength, f32 speed, f32 seconds, f32);      /* the picture shakes */
extern s64 D_006A2F28;                                              /* the number for the next attack */

/* The face (original file player/normal) */
void PlayerFace_setMood(PlayerFace *self, s32 mood);
void PlayerFace_update(PlayerFace *self);
void PlayerFace_blink(PlayerFace *self);

/* Motions and their names (original file player/attack) */
MotionPlayer *MotionPlayer_queueMotion(MotionPlayer *self, const MotionClip &clip, s32 blendFrames, f32 speed);   /* starts a motion */
MotionPlayer *MotionPlayer_clearQueue(MotionPlayer *self);                    /* ends the motions that blend */
MotionClip playerMotion_makeWhole(const char *name);                /* the whole motion at normal speed */
MotionClip playerMotion_make(const char *name, const MotionPart &part);
s32 playerMotion_find(MotionClip *clip, const char *name, const MotionPart &part);     /* true if this costume has one */
s32 playerMotion_findWhole(MotionClip *clip, const char *name);
f32 PlayerBody_getMotionLength(PlayerBody *self);                     /* frames */
const char *PlayerBody_getMotionName(PlayerBody *self, const char *name, s32 part);    /* "run_?" becomes "run_s", "run_w" or "run_h": how he holds the gadget */
MotionPlayer *PlayerBody_getMotionPlayer(PlayerBody *self);           /* to start another motion of the whole body */
void PlayerBody_playStanding(PlayerBody *body, s32 blendFrames);
s32 playerFile_hasPart(const void *name, s32 place, const char *part);
const char *playerFile_getCharacter(s32 character);                 /* "b" or "g" */
const char *playerFile_getCostume(s32 costume);                     /* "nrm", "knt", ... */
void player_setChildAlive(s32 number, bool on);
}

/* Frames of 1/60 second as updates of the game. The numbers in the sources end in .499998: the original added a half. */
static inline s32 updatesOf(f32 frames)
{
    return (s32)(game_pictureRate * frames * 0.016666666f);
}

/* Gives him this speed at once. */
static inline void setVelocity(PlayerBody *body, u128 velocity)
{
    body->setFlatSpeed(Vector_withHeight(velocity, 0.0f));
    body->setRiseSpeed(simd_getY(velocity));
}

/* The motion that plays now. */
static inline MotionTrack *playing(PlayerBody *body)
{
    return PlayerBody_getMotion(body)->layers->current;
}

/* The motion that was started last. */
static inline MotionTrack *started(MotionPlayer *player)
{
    return (MotionTrack *)player->newest;
}

/* matching device: in a few functions each clip has a place of its own on the stack, also in branches of which only one is taken.
 * There they are declared as this and filled through a pointer. */
struct ClipSpace {
    u128 words[3];

    operator const MotionClip &() const { return *(const MotionClip *)this; }
};
extern "C" void playerMotion_makeInto(ClipSpace *clip, const char *name, const MotionPart &part) asm("playerMotion_make");
extern "C" void playerMotion_makeWholeInto(ClipSpace *clip, const char *name) asm("playerMotion_makeWhole");

/* Starts a motion of the whole body: over the one that plays, within blendFrames. speed: 1.0 is as it was made. */
static inline MotionPlayer *play(PlayerBody *body, const MotionClip &clip, s32 blendFrames, f32 speed)
{
    return MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(body), clip, blendFrames, speed);
}

/* The same for a motion that ends instead of beginning again. */
static inline void playOnce(PlayerBody *body, const MotionClip &clip, s32 blendFrames, f32 speed)
{
    started(play(body, clip, blendFrames, speed))->once = true;
}

#endif
