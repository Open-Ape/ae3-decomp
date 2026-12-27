#ifndef GAME_PLAYER_NINJA_H
#define GAME_PLAYER_NINJA_H

/*
 * The costume of the ninja (Miracle Ninja).
 *
 * What the ninja can do; the damage comes from the row of the costume in the table "costumeconfig.exdb":
 *
 *   StandSwing    right stick while standing: a spin with the sword                           damage_std1, 2, 3
 *   LieSwing      right stick while lying                                                      damage_cr1
 *   JumpSwing     right stick in the air: the sword turns three times                          damage_jp1, damage_sp1, damage_sp2
 *                 (three numbers: for the first, the second and all further hits of one swing)
 *   SpawnChild    right stick pushed 8 times: makes two helpers, the children, who hit too     damage_sp3
 *   Buster        button for catching: two children fly to a monkey and hold it
 *   WallRunning   jump against a wall of the right kind: runs along it for 200 units and jumps off
 *   Glide         the jump button is held in the air: hangs on a large cloth and sails down
 *
 * Besides, the player looks like a piece of wood while hiding (updateDisguise), and only the ninja can run on ropes
 * (CostumeAction::runOnRope).
 *
 * The names of the actions, NinjaChild and the texts are the original ones, all others are ours. "Updates" are calls of update:
 * 60 or 50 in a second. Frames are those of a motion, 60 in a second.
 */

#include "game/gadgets/slingshot.h"
#include "game/player/costume_base.h"
#include "game/player/matrix.h"
#include "motion_time.h"
#include "random_range.h"
#include "voice_line.h"

extern const Name16 BUSTER;

struct NinjaCostume;

/* matching device: an inline function that stays a function: the original compiler stopped putting functions into others when they
 * became too long. */
#define OUT_OF_LINE __attribute__((noinline))

/* Names of the files of a costume: "pl_HERO_COSTUME" and a part. It writes the name to the place of the first argument, which is
 * the same as returning it. */
typedef simd::Octaword MakeFileName(s32 costume, const char *part);
#define NAME_FILE ((MakeFileName *)playerFile_makePlayer)

/* The place of a child or of the cloth. */
struct Placement : Mover {
    Placement() { Mover_construct(this); }
};

/* matching device: handed over by reference, as with valueOf. */
static inline s32 numberOf(const s32 &number) { return number; }


/* What a child does. */
enum NinjaChildState {
    CHILD_APPEARS = 0,              /* blinks for half a second */
    CHILD_FOLLOWS = 1,              /* stays beside the player and moves the same way */
    CHILD_ATTACKS = 2,              /* the player swings the sword: it flies at an enemy and swings its own */
    CHILD_FLIES = 3,                /* Buster: it flies to the monkey and holds it */
    CHILD_RETURNS = 4               /* it flies back to the player */
};

/* One of the two helpers at the sides of the player. It takes three hits; three lights on it (jnt_signal1 to 3) show how many are
 * left. The original name of the class is NinjaChild. */
struct NinjaChildEntity : Entity {
    NinjaCostume *costume;          /* 0x58 */
    ModelHolder *model;             /* 0x5C */
    Placement place;                /* 0x60 */
    HitSpheres blade;               /* 0x330: the two ends of its sword */
    AimList targets;                /* 0x340 */
    u8 unknown_350[4];
    NinjaChildState mode;           /* 0x354 */
    s32 index;                      /* 0x358: 0 or 1: which of the two */
    f32 time;                       /* 0x35C: seconds; it sways with it */
    s32 wait;                       /* 0x360: updates until it can be seen */
    s32 blinks;                     /* 0x364: updates that are left of CHILD_APPEARS */
    s64 serial;                     /* 0x368: number of its hits in this swing */
    s32 lives;                      /* 0x370: hits that it can still take, 3 at the start */
    f32 safeTime;                   /* 0x374: seconds without new hits */
    bool temporary;                 /* 0x378: made for Buster only: it goes away when it is back */
    Vector middle;                  /* 0x380: 8 units above its place; the effect of the flight follows it */
    Vector goal;                    /* 0x390: where it flies to */
    s32 flightUpdates;              /* 0x3A0: counts down: in CHILD_FLIES until it starts, in CHILD_RETURNS until it turns round */

    NinjaChildEntity(NinjaCostume *owner, s32 number, u128 position, u8 follows);
    virtual ~NinjaChildEntity() throw();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void update();

    u128 where() const { return withY(place.position.flat.value, place.position.height.value); }

    void placeBlade();
    void followPlayer();
    void copyMotion(u8 atOnce);
    void beginAttack(u128 direction);
    void attack();
    void fly();
    void flyToMonkey(f32 keep, f32 push);
    void flyBack();
};                                  /* 0x3B0 */

/* The sword (model "nin_ktn"). */
struct NinjaSword : Gadget {
    HitSpheres blade;               /* 0x80: its two ends: jnt_grip and jnt_nmecha4 */
    s32 unknown_90;                 /* 0x90: 0 when it is taken into the hand */

    NinjaSword(PlayerBody *owner);
    virtual ~NinjaSword();
    virtual void onSelect();
    virtual void attach();
    virtual void setModelVisible(bool visible);

    void placeBlade();
} __attribute__((aligned(16)));                                  /* 0xA0 */

/* The piece of wood into which the player turns (model "wood"). */
struct NinjaLog : ModelHolder {
    u8 unknown_6C[0x34];
    NinjaCostume *costume;          /* 0xA0 */

    NinjaLog(NinjaCostume *owner);
    virtual ~NinjaLog();
    virtual void virtual_18();
} __attribute__((aligned(16)));                                  /* 0xB0 */

/* The cloth on which the ninja glides (model "cloth"). It is drawn while its size is above 0. */
struct NinjaCloth : ModelHolder {
    Placement place;                /* 0x070: relative to the player */
    NinjaCostume *costume;          /* 0x340 */
    bool open;                      /* 0x344 */

    NinjaCloth(NinjaCostume *owner);
    virtual ~NinjaCloth();

    void draw();
    void animate();
    void setOpen(u8 opens) OUT_OF_LINE;
};                                  /* 0x350 */

/* The three models of the costume. */
struct NinjaModels {
    ModelHolder *items[3];

    NinjaModels() OUT_OF_LINE;
    NinjaModels(ListIsInside) { clear(); }
    void clear()
    {
        for (u32 i = 0; i < 3; i++)
            items[i] = 0;
    }
    ~NinjaModels() OUT_OF_LINE;
};

enum { NINJA_CHILDREN = 2 };


struct NinjaCostume : Costume {
    NinjaModels models;             /* 0x30: the clothes, the piece of wood, the cloth */
    /* matching device: the functions of this struct read it as *(children + i), which gives another order of additions. */
    NinjaChildEntity *children[NINJA_CHILDREN]; /* 0x3C */
    bool disguised;                 /* 0x44: the player is a piece of wood */
    bool childrenSent;              /* 0x45: the children fly to a monkey */
    bool swinging;                  /* 0x46: the player swings the sword */
    u128 sendPoint;                 /* 0x50: where they fly to when there is no monkey */
    f32 glideWait;                  /* 0x60: seconds for which the jump button has been held in the air */
    u128 wallPoint;                 /* 0x70: 2 units in front of the wall */
    u128 wallNormal;                /* 0x80 */
    s32 wallUpdates;                /* 0x90: above 0: there is such a wall; found again for 2.5 frames each time */

    NinjaCostume(PlayerBody *owner);        /* NinjaCostume_construct */
    NinjaCostume(PlayerBody *owner, ListIsInside) __attribute__((always_inline));
    NinjaCostume(PlayerBody *owner, ListIsCalled) __attribute__((always_inline));
    virtual ~NinjaCostume();
    virtual void preDraw();
    virtual void update();

    NinjaLog *log() { return (NinjaLog *)models.items[1]; }
    NinjaCloth *cloth() { return (NinjaCloth *)models.items[2]; }

    void attachCloth();
    void createChild(s32 index, u8 follows, u8 temporary);
    void removeChild(s32 index);
    u128 getChildPlace(s32 side, f32 distance);
    void restoreChildren() OUT_OF_LINE;
    void beginChildHits();
    void hitWithChildren(f32 from, f32 to);

    void sendChildren();
    void recallChildren();
    void holdChildren();
    s32 getChildrenMiddle(u128 *point);
    s32 areChildrenBack() OUT_OF_LINE;

    void updateDisguise();
    void findWall();
    s32 wantsToGlide();
};                                  /* 0xA0 */


struct NinjaAction : CostumeAction {
    NinjaCostume *ninja;            /* 0x38: the same as costume */

    NinjaAction(PlayerBody *owner, NinjaCostume *worn) : CostumeAction(owner, worn), ninja((NinjaCostume *)costume) {}
    virtual ~NinjaAction();
    virtual void onPutOn();
    virtual PlayerState *chooseAttack();
    virtual s32 takeHit(Entity *source, s32 shape, const Hit *hit, s32 *answer);

    PlayerState *getAttack();
};                                  /* 0x40 */

/* What the three swings of the sword have in common. The children swing theirs at the same time. */
struct NinjaSwing : SwingAction {
    NinjaCostume *ninja;            /* 0x168 */
    s32 unknown_16C;
    f32 childHitFrom, childHitTo;   /* 0x170: frames between which the children hit */
    f32 damage[3];                  /* 0x178: of the first hit of a swing, the second and all others; 0: as before */

    void hitWithSword(f32 from, f32 to);
    NinjaSwing(u128 name, NinjaCostume *worn, f32 first, f32 second, f32 third);
    virtual ~NinjaSwing();
    virtual void beginSwing();
    virtual PlayerState *updateSwing();
    virtual void beginMotion() {}                       /* 0x20 */
    virtual PlayerState *updateMotion() { return 0; }   /* 0x24 */
};

/* Standing: the player slides on and turns three times. */
struct NinjaStandSwing : NinjaSwing {
    u128 slideDirection;            /* 0x190 */
    Tween slide;                    /* 0x1A0: the way along it */
    s32 unknown_1B8;
    bool unknown_1BC;
    s32 updatesToTrail;             /* 0x1C0: until the sword draws its next trail */

    NinjaStandSwing(NinjaCostume *worn) OUT_OF_LINE;
    virtual ~NinjaStandSwing();
    virtual void beginMotion();
    virtual PlayerState *updateMotion();
};                                  /* 0x1D0 */

struct NinjaLieSwing : NinjaSwing {
    NinjaLieSwing(NinjaCostume *worn);
    virtual void beginMotion();
    virtual PlayerState *updateMotion();
};                                  /* 0x190 */

/* In the air. When the player lands during the swing, StandSwing can follow. */
struct NinjaJumpSwing : NinjaSwing {
    s32 repeatsLeft;                /* 0x184: of the motion; each one draws a new trail */

    NinjaJumpSwing(NinjaCostume *worn);
    virtual PlayerState *land();
    virtual void beginMotion();
    virtual PlayerState *updateMotion();
};                                  /* 0x190 */

struct WallRunCamera;
struct NinjaWallRun;

struct WallRunCamera : CameraHook {
    NinjaWallRun *action;           /* 0x0C */

    WallRunCamera(s32 rank) : CameraHook(rank) {}
    virtual ~WallRunCamera();
    virtual void aim(FollowCamera *camera);
};

/*
 * Runs along a wall:
 *
 *   begin   turns the player into the direction of the run, with a random tilt
 *   wait    10.5 frames
 *   start   the motion of running; the way is measured from here
 *   run     200 units, or until the wall ends or the stick was let go for 0.15 seconds
 *   stop    lets go of the wall
 *   leap    away from the wall, 45 degrees to the side
 */
struct NinjaWallRun : PlayerState {
    NinjaCostume *ninja;                    /* 0x2C */
    PlayerState *(NinjaWallRun::*step)();   /* 0x30 */
#ifdef VERSION_SCPS_15096
    u128 velocity;                  /* 0x40 */
    f32 side;                       /* 0x50 */
    s32 updatesLeft;                /* 0x54: of the run */
#else
    u128 origin;                    /* 0x40: where the run began */
    u128 velocity;                  /* 0x50: units per update */
    f32 side;                       /* 0x60: 1 or -1: along the wall, or the other way */
#endif
    f32 speed;                      /* 0x64: units per update: 150 per second */
    f32 tilt;                       /* 0x68: radians; only the first step sets it */
    f32 stickTime;                  /* 0x6C: seconds without the stick */
    s32 updatesToCamera;            /* 0x70: until the camera turns behind the player */
    s32 updatesToStart;             /* 0x74 */
    s32 updatesToStep;              /* 0x78: until the next sound of a foot */
    s32 leapStep;                   /* 0x7C: 0 before the leap, 1 after it */
    Tween rise;                     /* 0x80: the player climbs 5 units at the start */
    f32 cameraTime;                 /* 0x98: seconds until the camera changes once more */
    WallRunCamera camera;           /* 0x9C */

    NinjaWallRun(NinjaCostume *worn) OUT_OF_LINE;
    virtual ~NinjaWallRun();
    virtual PlayerState *update();

    PlayerState *begin();
    PlayerState *wait();
    PlayerState *start();
    PlayerState *run();
    PlayerState *stop();
    PlayerState *leap();
};

/* Catches a monkey: both children fly to it, and when they are there (8 units) the monkey is caught. */
struct NinjaBuster : PlayerState {
    NinjaCostume *ninja;            /* 0x2C */
    PlayerState *(NinjaBuster::*step)(); /* 0x30: begin, then send */
    bool sent;                      /* 0x38 */
    bool caught;                    /* 0x39: the sword stays hidden then */
    s32 updatesToSend;              /* 0x3C */
    s32 updatesLeft;                /* 0x40: then the player stands up again */

    NinjaBuster(NinjaCostume *worn)
        : PlayerState(BUSTER.name, worn->player), ninja(worn), step(&NinjaBuster::begin), sent(false), caught(false),
          updatesToSend(0), updatesLeft(0)
    {
    }
    virtual ~NinjaBuster();
    virtual PlayerState *update();

    PlayerState *begin();
    PlayerState *send();
};                                  /* 0x50 */

/* Makes the two children: the player turns three times in a cloud of smoke. */
struct NinjaSpawn : PlayerState {
    NinjaCostume *ninja;                /* 0x2C */
    PlayerState *(NinjaSpawn::*step)(); /* 0x30: begin, then run */
    s32 updatesLeft;                    /* 0x38 */

    NinjaSpawn(NinjaCostume *worn);
    virtual ~NinjaSpawn();
    virtual PlayerState *update();

    PlayerState *begin();
    PlayerState *run();
};                                  /* 0x40 */

/* Glides on the cloth: it opens, carries the player up a little or down, and folds near the ground. */
struct NinjaGlide : PlayerState {
    NinjaCostume *ninja;                /* 0x2C */
    PlayerState *(NinjaGlide::*step)(); /* 0x30 */
    Tween turn;                         /* 0x38: runs while the player rises; its end opens the cloth again */

    NinjaGlide(NinjaCostume *worn);
    virtual ~NinjaGlide();
    virtual PlayerState *update();

    PlayerState *begin();
    PlayerState *open();
    PlayerState *beginRise();
    PlayerState *rise();
    PlayerState *beginFall();
    PlayerState *fall();
    PlayerState *close();
    PlayerState *leave();
    PlayerState *steer();
};                                  /* 0x50 */

extern "C" {
CostumeAction *NinjaCostume_create(PlayerBody *player);
PlayerState *NinjaStandSwing_create(NinjaCostume *ninja);
PlayerState *NinjaLieSwing_create(NinjaCostume *ninja);
PlayerState *NinjaJumpSwing_create(NinjaCostume *ninja);
PlayerState *NinjaWallRun_create(NinjaCostume *ninja);
PlayerState *NinjaBuster_create(NinjaCostume *ninja);

/* For the enemies: the children of the player, 0 to 2. */
s32 countNinjaChildren(MainPlayerInterface *link);
u128 getNinjaChildPoint(MainPlayerInterface *link, s32 number);
s32 findNinjaChild(MainPlayerInterface *link, u128 point, u128 *found);

extern NinjaSword *ninjaSword;      /* while the costume is worn, else 0 */
}

/* What the functions of the ninja call. */

struct ChainSetup;
struct ColorStep;

/* The same as LineHit_construct for a sphere. */
extern "C" void LineHit_constructThick(LineHit *, u128 from, u128 to, s32, s32, u8, f32 radius);

enum { WALL_FOR_NINJA = 8 };        /* a bit of WallHit_getFlags */


/* The place of a thrown thing. */
struct BodyPlace {
    u8 unknown_00[0x10];
    u128 ground;                    /* 0x10 */
    u8 unknown_20[0x2C];
    f32 height;                     /* 0x4C */
};

/* The same functions as in the player's own headers, with other types of the arguments. */
void ModelChains_add(ModelParts *, s32 number, const ChainSetup &, s32) asm("ModelChains_add");
void ModelNode_update(GadgetModel *) asm("ModelNode_update");                        /* moves the motion of the model on */
void ModelHolder_runPreDraw(ModelHolder *) asm("ModelHolder_runPreDraw");                  /* before it is drawn */
void ModelHolder_runUpdate(ModelHolder *) asm("ModelHolder_runUpdate");                  /* its update */
void ModelHolder_removeMover(ModelHolder *) asm("ModelHolder_removeMover");                  /* takes the body away */
void player_setChildAlive(s32 bits, u8 on) asm("player_setChildAlive");                /* which helpers a costume has; the genie of the magician uses it too */

extern "C" {
/* Chains of bones */
void PlayerCostume_addGirlsHair(NinjaCostume *, s32 number);     /* the hair of the girl */

/* Models */
void Model_setContext(ModelObject *, s32 mode);        /* how the model is drawn; the meaning of the numbers is not known */
void Animator_onModelMtxChanged(Animator *);                     /* the matrices have changed */
void boss_ColorFlash_stop(void *colors);                   /* ends the series of colors */
void boss_ColorFlash_start(void *colors, const ColorStep *steps, f32 speed, f32 strength);
const ColorStep *colorFlash_getDamageKeys();                   /* the colors after a hit */

/* Bodies that can be thrown */
void FallingBody_addSphere(void *body, u128 point, f32 radius);     /* adds a sphere */
void FallingBody_setWeight(void *body, f32);
void FallingBody_setTurn(void *body, Vector axis, f32 speed);     /* how it turns */
void FallingBody_setRightTurns(void *body, f32);
void FallingBody_setPivot(void *body, Vector middle);
void FallingBody_throwTo(void *body, Vector from, Vector to, f32 seconds, f32 height, f32 probe);    /* throws it in an arc */
BodyPlace *FallingBody_getPath(void *body);
void FallingBody_shift(void *body, u128 way);           /* moves it on */

/* Motions */
MotionPlayer *MotionPlayer_clearQueue(MotionPlayer *);         /* to start a new motion on this layer */
void MotionPart_construct(PlainMotionPart *part, s32);          /* the whole motion */
void MotionClip_construct(PlainMotionClip *request, const simd::Octaword *name, const PlainMotionPart *part);

/* Placements */
void Mover_steerTo(Mover *, u128 goal, f32 keep, f32 push); /* velocity = velocity * keep + direction to the goal * push */
s32 PointTween_keepAway(Mover *, u128 point, f32 radius);     /* not nearer to the point than radius */
s32 PointTween_keepWithin(Mover *, u128 point, f32 radius);     /* not farther away than radius */

/* Hits and targets */
void AimTarget_refresh(Target *);                       /* reads its place anew */
s32 WallHit_getFlags(const LineHit *);                  /* bits of the ground or wall that the ray has met */
void collision_addSphere(s32 group, u128 middle, f32 radius, Entity *entity, s32 part);   /* enters a sphere that can be hit */
void Entity_kill(Entity *);
const char *player_getTrailEffect();                        /* the effect for the trail of a weapon, by hero */

/* What the player does next */
PlayerState *FlyerRising_create(PlayerBody *, s32 blendFrames);   /* FlyerRising */
PlayerState *FlyerFalling_create(PlayerBody *, s32 blendFrames);   /* FlyerFalling */
PlayerState *SimpleCatch_create(PlayerBody *, s32 how);           /* Getyou */
void PlayerBody_bounce(PlayerBody *, f32 up);               /* throws the player forwards and up */

/* Sounds and effects */
void PlayerEffects_playSoundAtBodyWithVolume(PlayerEffects *voice, const char *sound, f32 volume);
void PlayerEffects_playAtJoint(PlayerEffects *voice, EffectNumber *result, s32 joint, const char *effect, f32 size);

/* Trails */
void Swing_renewSerial(Swing *);                        /* ends the trail that is drawn */
u128 randomDirectionInSpace();                               /* a random direction */

/* The saved state */
s32 player_isChildAlive(s32 bits);
}

/* matching device: effects_playAlong with the position and the size as whole numbers of 128 bits. */
typedef EffectNumber *StartEffect(EffectNumber *result, const simd::Octaword *effect, u128 position, u128 size, u128 direction);
#define startEffect ((StartEffect *)effects_playAlong)

/* Starts a track from where it is now. */
#define TURN_TRACK(track, last, seconds, shape) \
    do { \
        f32 none = 0.0f; \
        (track).time = none; \
        (track).start = (track).value; \
        (track).end = (last); \
        (track).duration = (seconds); \
        (track).time = lesser((track).time, (seconds)); \
        (track).curve = (shape); \
    } while (0)

/* Sets a track to one number and starts it towards another. */
#define RUN_TRACK(track, first, last, seconds, shape) \
    do { \
        f32 none = 0.0f; \
        (track).time = none; \
        (track).start = (track).end = (track).value = (first); \
        (track).end = (last); \
        (track).duration = (seconds); \
        (track).time = lesser((track).time, (seconds)); \
        (track).curve = (shape); \
    } while (0)

/* The same. matching device: the time is copied from the duration. */
#define RUN_OWN_TRACK(track, first, last, seconds, shape) \
    do { \
        (track).duration = 0.0f; \
        (track).time = (track).duration; \
        (track).start = (track).end = (track).value = (first); \
        (track).end = (last); \
        (track).duration = (seconds); \
        (track).time = lesser((track).time, (seconds)); \
        (track).curve = (shape); \
    } while (0)

/* What hangs at the back of the model: the muffler, or the girl's sash. */
static inline HangingChain *firstChainOf(PlayerBody *player) { return ((ModelParts *)player->model->chains)->chains[0]; }

/* The rest of this file is the functions that the original had inside the classes. */

/* The 128 bits of a vector that was just computed, and the way back.
   matching device: the compiler cannot cast the result of an inline function between these types directly. */
static inline u128 bits(const Vector &v)
{
    return (u128)v;
}
static inline Vector asVector(const u128 &v)
{
    return (Vector)v;
}

inline NinjaModels::NinjaModels() { clear(); }

inline NinjaModels::~NinjaModels()
{
    s32 i = 3;
    do {
        s32 last = i - 1;
        /* matching device: another order of the sum than with items[last]. */
        if (*(items + last)) {
            delete *(items + last);
            *(items + last) = 0;
        }
        i = last;
    } while (i != 0);
}

/* Texts of actions. */
extern const Name16 STAND_SWING, LIE_SWING, JUMP_SWING, WALL_RUNNING, BUSTER, GLIDE, FLYER_RISING, FLYER_FALLING;

/* Sets a number at once. */
static inline void holdTrack(Tween &track, f32 number) { HOLD_TWEEN(track, number); }

/* An empty name. */
struct NoName : simd::Octaword {
    NoName() { lo = 0; hi = 0; }
};

/* Stops a track at a number, as one expression.
   matching device: as several statements it is too long for the compiler to put it into the constructor of the costume. */
#define stoppedAt(track, number) \
    ((track).start = (track).end = (track).value = (number), (track).duration = 0.0f, (track).time = 0.0f)

inline NinjaLog::NinjaLog(NinjaCostume *owner)
    : ModelHolder(NAME_FILE(COSTUME_NINJA, "wood"), Octaword_fromText(""), 1), costume(owner)
{
}

inline NinjaLog::~NinjaLog() {}

inline NinjaCloth::NinjaCloth(NinjaCostume *owner)
    : ModelHolder(NAME_FILE(COSTUME_NINJA, "cloth"), NoName(), 1), costume(owner), open(false)
{
    stoppedAt(place.scale.flat, 0);
    stoppedAt(place.scale.height, 0.0f);
    stoppedAt(place.offset.flat, 0);
    stoppedAt(place.offset.height, 0.0f);
}

inline NinjaCloth::~NinjaCloth() {}

inline NinjaSword::NinjaSword(PlayerBody *owner) : Gadget(simd::Octaword(gadget_getModelName("nin_ktn")), owner, GADGET_COSTUME), blade(2)
{
    ninjaSword = this;
}

inline NinjaSword::~NinjaSword()
{
    ninjaSword = 0;
}

inline void NinjaSword::onSelect()
{
    unknown_90 = 0;
}

/* The sword does not spring up as other gadgets do. */
inline void NinjaSword::setModelVisible(bool visible)
{
    ModelNode_setShown(model, visible);
}

inline NinjaSwing::NinjaSwing(u128 name, NinjaCostume *worn, f32 first, f32 second, f32 third)
    : SwingAction(name, worn->player), ninja(worn), unknown_16C(0)
{
    damage[0] = first;
    damage[1] = second;
    damage[2] = third;
}

/* The sword hits between two frames of the motion, up to 99 times in one swing. */
inline void NinjaSwing::hitWithSword(f32 from, f32 to)
{
    swing.hitsPerSwing = swing.hitsLeft = 99;
    setHits(from, to, damage[0]);
    swing.hitPoints = ninjaSword->blade.spheres;
}

inline NinjaSwing::~NinjaSwing()
{
    ninja->swinging = false;
}

inline NinjaLieSwing::NinjaLieSwing(NinjaCostume *worn)
    : NinjaSwing(LIE_SWING.name, worn, costumeRow()->damageCrouch, 0.0f, 0.0f)
{
    swing.brake = 2.0f;
    hitWithSword(14.0f, 18.1f);
    swing.voice = VOICE_LINE(43);
    swing.sound = "COM3_KUNAI_Swing";
    setTrail(player_getTrailEffect(), 12.0f, -1.0f, 0.11f);
    swing.flags = 1;
    swing.noticeReach = 3;
}

inline NinjaJumpSwing::NinjaJumpSwing(NinjaCostume *worn)
    : NinjaSwing(JUMP_SWING.name, worn, costumeRow()->damageJump, costumeRow()->damageSpecial[0],
                 costumeRow()->damageSpecial[1])
{
    hitWithSword(8.0f, 16.1f);
    swing.sound = 0;
    swing.voice = VOICE_LINE(43);
    setTrail(player_getTrailEffect(), 7.0f, -1.0f, 0.11f);
    swing.noticeReach = 2;
}

/* Makes an object at a place that is there already. */
inline void *operator new(__SIZE_TYPE__, void *place) { return place; }

/* The size of the model of a child: the class is aligned to 16 in the original, which its header leaves out. */
enum { CHILD_MODEL_SIZE = 0x70 };

/* The child stands where the player is; it can be seen after 0.24 seconds, the second one after 0.41. */
inline NinjaChildEntity::NinjaChildEntity(NinjaCostume *owner, s32 number, u128 where, u8 follows)
    : Entity("NinjaChild", sizeof(NinjaChildEntity), Octaword_fromText("child"), ENTITY_PLAYER), costume(owner),
      model(new (operator new(CHILD_MODEL_SIZE)) ModelHolder(NAME_FILE(COSTUME_NINJA, "child"), Octaword_fromText(""), 2)), blade(2), targets(2), index(number)
{
    lives = 3;
    serial = 0;
    safeTime = 0.0f;
    temporary = false;
    flightUpdates = 0;
    (u128 &)position = where;
    u128 flat = withY(where, 0.0f);
    HOLD_TWEEN(place.position.flat, flat);
    f32 height = simd_getY(where);
    HOLD_TWEEN(place.position.height, height);
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "atk_s_02");
    MotionPlayer_queueMotion(MotionPlayer_clearQueue(((ModelMotion *)model->model->entries)->layers), &motion, 5, 1.0f)->newest->tracks[0].once = 1;
    mode = follows ? CHILD_FOLLOWS : CHILD_APPEARS;
    time = 0.0f;
    wait = (s32)((number * 0.166667f + 0.24f) * game_pictureRate);
    blinks = (s32)(game_pictureRate * 0.5f);
}

inline NinjaChildEntity::~NinjaChildEntity() throw() {}

/* normalize. matching device: the result takes the register of the vector. */
static inline Vector normalizeInPlace(Vector v)
{
    Vector r = dotVec(v, v);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, r, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

/* packPair. matching device: `shared` gets one more use, which decides its register. */
static inline VectorWords packPairWith(f32 low, f32 high, VectorWords shared)
{
    VectorWords pair;
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(high), "r"(low), "r"(shared));
    return pair;
}

/* The wood is 13 units long and 3.5 thick. It jumps up 7 units and falls back in 20 frames, turning around a random axis. */
inline void NinjaLog::virtual_18()
{
    PlayerBody *player = costume->player;
#ifdef VERSION_SCPS_15096
    void *body = this->body;
#else
    register void *body asm("s5") = this->body;     /* matching device: register pin */
#endif
    VectorWords none = (VectorWords)packPair(0.0f, 0.0f);
    Vector bottom = (Vector)__builtin_mips5900_ppacw(none, none);
    Vector top = (Vector)__builtin_mips5900_ppacw(none, packPairWith(0.0f, 13.0f, none));
    FallingBody_addSphere(body, (u128)bottom, 3.5f);
    FallingBody_addSphere(body, (u128)top, 3.5f);
    FallingBody_setWeight(body, 6.0f);
    FallingBody_setRightTurns(body, 5.0f);
    FallingBody_setPivot(body, scale(add(bottom, top), 0.5f));
    u128 random = randomDirectionInSpace();
    Vector flat = (Vector)makeVec(1.0f, 1.0f, randomUpTo(0.5f), 0.0f);
    Vector axis = normalizeInPlace(__builtin_mips5900_vmul(15, (Vector)random, flat, flat));
#ifdef VERSION_SCPS_15096
    randomRange(0.2f, 0.2f);        /* drawn, but the range is empty */
    FallingBody_setTurn(body, axis, 0.2f);
#else
    FallingBody_setTurn(body, axis, randomRange(0.2f, 0.2f));
#endif
    Vector start = add(asVector(placeOf(player)), (Vector)__builtin_mips5900_ppacw(none, (VectorWords)packPair(0.0f, 2.0f)));
    FallingBody_throwTo(body, start, start, game_pictureTime * 20.0f, 7.0f, valueOf(0.0f));
}

/* The children look for an enemy in the direction of the swing and make the same motion. */
inline void NinjaSwing::beginSwing()
{
    beginMotion();
    for (s32 i = 0; i < NINJA_CHILDREN; i++) {
        NinjaChildEntity *child = ninja->children[i];
        if (child) {
            child->beginAttack(swing.direction);
            child->copyMotion(true);
        }
    }
    ninja->swinging = true;
    ninja->beginChildHits();
}

/* The x, y and z of a vector. matching device: by value, so that the vector stays in its register. */
static inline f32 xOf(u128 v)
{
    f32 x;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 zOf(u128 v) { return xOf((u128)__builtin_mips5900_pcpyud((VectorHalves)v, (VectorHalves)(s128)0)); }

static inline f32 yOf(u128 v) { return xOf((u128)__builtin_mips5900_prot3w((VectorWords)v)); }

/* The smaller and the larger one of two whole numbers, in one instruction each. */
static inline s32 smaller(s32 a, s32 b)
{
    VectorWords words;
    s32 result;
    __asm__("pminw %0,%1,%2" : "=r"(words) : "r"(a), "r"(b));
    __asm__("sll %0,%1,0" : "=r"(result) : "r"(words));
    return result;
}

static inline s32 larger(s32 a, s32 b)
{
    VectorWords words;
    s32 result;
    __asm__("pmaxw %0,%1,%2" : "=r"(words) : "r"(a), "r"(b));
    __asm__("sll %0,%1,0" : "=r"(result) : "r"(words));
    return result;
}

/* Every frame. The damage depends on how many hits this swing has dealt: it began with 99 (hitsLeft). */
inline PlayerState *NinjaSwing::updateSwing()
{
    f32 power = damage[smaller(larger(99 - swing.hitsLeft, 0), 2)];
    if (power > 0.0f)
        swing.power = power;
    ninja->hitWithChildren(childHitFrom, childHitTo);
    PlayerBody_lean(body, 30.0f * DEGREE, 0.3f, 6.0f, 0.1f);
    return updateMotion();
}

inline NinjaStandSwing::NinjaStandSwing(NinjaCostume *worn)
    : NinjaSwing(STAND_SWING.name, worn, costumeRow()->damageStand[0], costumeRow()->damageStand[1],
                 costumeRow()->damageStand[2])
{
    CLEAR_TWEEN(slide);
    unknown_1B8 = 0;
    unknown_1BC = false;
    updatesToTrail = 0;
    swing.brake = slide.time;
    hitWithSword(9.0f, 29.0f);
    swing.voice = VOICE_LINE(44);
    swing.sound = 0;
    setTrail(player_getTrailEffect(), 13.0f, -1.0f, 0.11f);
    swing.noticeReach = 1;
}

inline void NinjaLieSwing::beginMotion()
{
    /* matching device: register pin */
    register PlayerBody *player asm("s1") = this->body;
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "lie_s_atk");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 2, 1.5f)->newest->tracks[0].once = 1;
    childHitFrom = 14.0f;
    childHitTo = 18.1f;
}

inline PlayerState *NinjaLieSwing::updateMotion() { return 0; }

/* The frames 6 to 22 of the motion play three times, at 1.5 times the speed. */
inline void NinjaJumpSwing::beginMotion()
{
    PlayerBody *player = this->body;
    PlainMotionClip motion;
    PlainMotionPart part;
    MotionPart_constructBetweenFrames(&part, 1.5f, 6.0f, 22.0f);
    playerMotion_make(&motion, "jp1_s_atk", &part);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 3, 1.0f)->newest->tracks[0].once = 3;
    repeatsLeft = 4;
    childHitFrom = 8.0f;
    childHitTo = 16.1f;
}

/* The sword draws a new trail each time the motion begins again. */
inline PlayerState *NinjaJumpSwing::updateMotion()
{
    PlayerBody *player = this->body;
    s32 left = playedMotion(player)->once;
    if (left < repeatsLeft) {
        repeatsLeft = left;
        Swing_renewSerial(&swing);
        swing.trail.started = false;
        swing.trail.startFrame = 7.0f;
        PlayerEffects_playSoundAtBody(&player->effects, "COM3_KUNAI_Swing");
    }
    player->mover.shift = (u128)makeVec(0.0f, 0.0f, 0.0f, 0.0f);
    return 0;
}

inline PlayerState *NinjaJumpSwing::land()
{
    if (!wantsNext())
        return 0;
    return NinjaStandSwing_create(ninja);
}

inline NinjaWallRun::NinjaWallRun(NinjaCostume *worn)
    : PlayerState(WALL_RUNNING.name, worn->player), ninja(worn), step(&NinjaWallRun::begin),
#ifdef VERSION_SCPS_15096
      updatesLeft(0),
#endif
      updatesToCamera(0), updatesToStart(0), updatesToStep(0),
      /* matching device: the track is cleared before the camera is made. */
      camera((rise.time = 0.0f, rise.duration = 0.0f, rise.curve = 0, rise.value = 0.0f, rise.start = 0.0f, rise.end = 0.0f, 101))
{
    camera.action = this;
}

/* transform with the rows one by one. matching device: the rows are values, so that they can stay in registers. */
static inline Vector asRow(u128 row) { return (Vector)row; }
static inline Vector transformBy(u128 x, u128 y, u128 z, u128 w, Vector v)
{
    Vector r = __builtin_mips5900_vmulbc(15, asRow(x), v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, asRow(y), v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, asRow(z), v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, asRow(w), v, 8, r);
}

static inline f32 signOf(f32 number) { return number < 0.0f ? -1.0f : 1.0f; }

/* Gives the player this velocity at once. */
static inline void throwPlayer(PlayerBody *player, u128 velocity)
{
    u128 flat = Vector_withHeight(velocity, 0.0f);
    HOLD_TWEEN(player->mover.velocity.flat, flat);
    f32 up = simd_getY(velocity);
    HOLD_TWEEN(player->mover.velocity.height, up);
}

/* (0, 1, 0), the fourth number is 0. */
static inline Vector upwards()
{
    Vector up;
    up = __builtin_mips5900_vsub(13, vf0, vf0, up);
    return __builtin_mips5900_vaddbc(2, vf0, vf0, 8, up);
}

/* A number of whole frames as updates, rounded. */
static inline s32 roundedUpdates(s32 frames) { return (s32)(((f32)frames + 0.499999f) * game_pictureRate * 0.016666666f); }

/* The stick says in which of the two directions along the wall the player runs. */
inline PlayerState *NinjaWallRun::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = STATE_NO_GADGET | STATE_KEEPS_COSTUME | STATE_KEEPS_LANDING | STATE_NO_GROUND;
    player->action = ACTION_PERFORM;
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "lie_s_start");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 4, 3.0f)->newest->tracks[0].once = 1;
#ifdef VERSION_SCPS_15096
    speed = 2.5f;
#else
    speed = 150.0f / player->frameRate;
#endif
    u128 stick = PlayerBody_getLeftDirection(player);
    u128 along = bits(normalize(asVector(withY(bits(cross((Vector)ninja->wallNormal, upwards())), 0.0f))));
    f32 &chosen = side;
    f32 direction = signOf(getX(dotVec((Vector)stick, (Vector)along)));
#ifdef VERSION_SCPS_15096
    updatesLeft = roundedUpdates((s32)(200.0f / speed));
#endif
    chosen = direction;
    Heading_turnTo(&player->mover.facing, bits(scale((Vector)along, side)), 600.0f * DEGREE);
    tilt = randomRange(-40.0f * DEGREE, 40.0f * DEGREE) * side;
    player->leanFrames = 0;
    HOLD_TWEEN(player->mover.lean, side * (-50.0f * DEGREE));
    player->mover.pivot = makeVec(0.0f, 4.0f, 0.0f, 0.0f);
    f32 angle = randomRange(25.0f * DEGREE, 45.0f * DEGREE);
    f32 seconds = randomRange(game_pictureTime * 30.0f, game_pictureTime * 90.0f);
    TURN_TRACK(player->mover.tilt, angle, seconds, easeBump);
    updatesToCamera = updatesOf(20.499998f);
    setPlace(player, ninja->wallPoint);
    stickTime = 0.0f;
    updatesToStart = updatesOf(10.499998f);
    PlayerEffects_playSoundAtBody(&player->effects, "COM3_Split");
    PlayerEffects_playSoundAtBody(&player->effects, "Mech_Dush_Start");
    EffectNumber effect;
    simd::Octaword name = Octaword_fromText("fx_pl_nin_smoke1");
    effects_playAlong(&effect, &name, (Vector)ninja->wallPoint, (Vector)makeVec(1.0f, 1.0f, 1.0f, 0.0f), ninja->wallNormal);
    cameras_shake(0.4f, 4.0f, 2.0f, 0.0f);
    step = &NinjaWallRun::wait;
    return PlayerState_updateAll(this);
}

inline PlayerState *NinjaWallRun::wait()
{
    if (--updatesToStart == 0) {
        step = &NinjaWallRun::start;
        return PlayerState_updateAll(this);
    }
    return 0;
}

/* The smaller of two numbers. matching device: the first one has a register of its own. */
static inline f32 lesserOfFirst(f32 a, f32 b)
{
    register f32 first asm("$f0") = a;
    f32 result;
    __asm__("min.s %0,%1,%2" : "=f"(result) : "f"(first), "f"(b));
    return result;
}

/* matching device: a number read out of a union; the compiler then keeps the order of this read and the stores around it. */
union Word {
    f32 number;
    s32 unknown;
};

inline PlayerState *NinjaWallRun::start()
{
    PlayerBody *player = this->body;
#ifndef VERSION_SCPS_15096
    origin = ninja->wallPoint;
#endif
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "run_s_02");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 10, 1.0f);
    f32 height = yOf((Vector)withY(player->mover.position.flat.value, ((const Word &)player->mover.position.height.value).number));
    /* matching device: a register of its own for the number. */
    asm("" : "+f"(height));
    updatesToStep = updatesOf(12.499998f);
    rise.duration = 0.0f;
    rise.end = height;
    rise.value = height;
    /* matching device: the cleared duration is read again, and not used for the time. */
    f32 elapsed = (const volatile f32 &)rise.duration;
    rise.time = 0.0f;
    f32 seconds = game_pictureTime * 8.0f;
    rise.duration = seconds;
    rise.end = height + 5.0f;
    rise.start = height;
    rise.time = lesserOfFirst(elapsed, seconds);
    rise.curve = easeOut;
    cameraTime = game_pictureTime * 60.0f;
    PlayerEffects_say(&player->effects, VOICE_LINE(45));
    PlayerEffects_addSmoke(&player->effects, 0.1f);
    step = &NinjaWallRun::run;
    return PlayerState_updateAll(this);
}

/* withY with the height as a whole number. matching device: the compiler can move this read past two of the stores before it. */
static inline u128 withY(u128 v, s32 y)
{
    VectorWords low;
    __asm__("pextlw %0,%2,%1" : "=r"(low) : "r"(v), "r"(y));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((VectorHalves)v, (VectorHalves)v), (VectorHalves)low);
}

inline PlayerState *NinjaWallRun::run()
{
    PlayerBody *player = this->body;
    u128 along = bits(normalize(asVector(withY(bits(cross((Vector)ninja->wallNormal, upwards())), 0.0f))));
    Tween &height = rise;
    bool letsGo = false;
    Vector way = scale(scale((Vector)along, side), speed);
    velocity = (u128)way;
    Vector perSecond = scale(way, player->frameRate);
    u128 flat = Vector_withHeight((u128)perSecond, 0.0f);
    HOLD_TWEEN(player->mover.velocity.flat, flat);
    f32 up = simd_getY((u128)perSecond);
    ((Word &)player->mover.velocity.height.value).number = up;
    ((Word &)player->mover.velocity.height.duration).number = 0.0f;
    ((Word &)player->mover.velocity.height.time).number = 0.0f;
    u128 next = withY(placeOf(player), (s32 &)rise.value);
    player->mover.velocity.height.end = up;
    player->mover.velocity.height.start = up;
    setPlace(player, next);
    Tween_update(&height);
    if (--updatesToCamera == 0)
        playerCamera_findInterface()->turnTo(0, 0, 0.0f);
    if (!PlayerBody_hasInput(player, INPUT_MOVE)) {
        stickTime += game_pictureTime;
        if (stickTime >= 0.15f)
            letsGo = true;
    }
    if (--updatesToStep == 0) {
        updatesToStep = updatesOf(6.4999986f);
        PlayerEffects_playSoundAtBody(&player->effects, "COM2_PC_FootStep_Stone");
        PlayerEffects_playAtJoint(&player->effects, 0, 9, "fx_com_SmokeRound", 1.0f);
    }
#ifdef VERSION_SCPS_15096
    bool ended = --updatesLeft == 0;
#else
    bool ended = length(asVector(withY(bits(subtract((Vector)placeOf(player), (Vector)origin)), 0.0f))) >= 200.0f;
#endif
    if (ended || letsGo || ninja->wallUpdates <= 0) {
        step = &NinjaWallRun::stop;
        return PlayerState_updateAll(this);
    }
    return 0;
}

inline PlayerState *NinjaWallRun::stop()
{
    PlayerBody *player = this->body;
    player->stateFlags &= ~STATE_NO_WALLS;
    PlayerBody_slowDown(player, 0.5f);
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "wal_s_land1");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 10, 1.3f)->newest->tracks[0].once = 2;
    PlayerEffects_playAtJoint(&player->effects, 0, 9, "fx_com_SmokeTrail", 1.0f);
    PlayerEffects_playAtJoint(&player->effects, 0, 10, "fx_com_SmokeTrail", 1.0f);
    leapStep = 0;
    step = &NinjaWallRun::leap;
    return PlayerState_updateAll(this);
}

/* 90 units per second along the ground, 180 upwards. */
inline PlayerState *NinjaWallRun::leap()
{
    PlayerBody *player = this->body;
    if (leapStep == 0) {
        Mover_reset(&player->mover);
        Matrix turn = rotationY(side * (45.0f * DEGREE));
        u128 speed = bits(transformBy(turn.row[0], turn.row[1], turn.row[2], turn.row[3], scale((Vector)player->mover.facing, 90.0f)));
        speed = withY(speed, 180.0f);
        u128 flat = Vector_withHeight(speed, 0.0f);
        HOLD_TWEEN(player->mover.velocity.flat, flat);
        f32 up = simd_getY(speed);
        /* matching device: this order of the fields. */
        player->mover.velocity.height.value = up;
        player->mover.velocity.height.end = up;
        player->mover.velocity.height.duration = 0.0f;
        player->mover.velocity.height.time = 0.0f;
        player->mover.velocity.height.start = up;
        player->air = AIR_JUMP;
        PlayerEffects_playSoundAtBody(&player->effects, "COM2_Get_Failure2");
        leapStep++;
    }
    if (leapStep == 1)
        PlayerBody_moveInAir(player);
    if (PlayerBody_isMotionOver(player))
        return PlayerFall_create(player, true, 1.0f, -300.0f);
    return 0;
}

inline NinjaBuster::~NinjaBuster()
{
    if (!caught)
        costumeOf(body)->showWeapon(true);
    ninja->recallChildren();
}

inline PlayerState *NinjaBuster::update() { return (this->*step)(); }

/* The player slides to a stop and disappears behind the children: the sword is hidden. In the air the player is thrown up a
 * little. */
inline PlayerState *NinjaBuster::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = STATE_NO_GADGET | STATE_KEEPS_LANDING;
    player->action = ACTION_ATTACK;
    PlayerBody_startSlide(player, -234.0f);
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "atk_s_02");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 5, 0.3f)->newest->tracks[0].once = 1;
    PlayerEffects_playSound(&player->effects, "COM3_Split");
    PlayerEffects_playSoundAtBodyWithVolume(&player->effects, "COM3_Rifle_Shoot", 0.5f);
    costumeOf(player)->showWeapon(false);
    if (PlayerBody_isInAir(player))
        PlayerBody_bounce(player, 30.0f);
    updatesToSend = updatesOf(8.499998f);
    updatesLeft = updatesOf(50.499996f);
    step = &NinjaBuster::send;
    return PlayerState_updateAll(this);
}

/* The children start after 8.5 frames at a monkey up to 80 units away, 45 degrees to each side. When both are there the monkey is
 * caught, if there is still one within 35 units. */
inline PlayerState *NinjaBuster::send()
{
    PlayerBody *player = this->body;
    StateRequest request;
    request.flags = --updatesLeft <= 0 ? REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_AIM | REQUEST_JUMP | REQUEST_LIE : REQUEST_REST_AT_END;
    request.frame = -1.0f;
    request.blendFrames = 10;
    PlayerState *next = playerState_createFromInput(player, request);
    if (next) {
        ninja->childrenSent = false;
        return next;
    }
    if (!sent && --updatesToSend == 0) {
        SearchCone cone;
        cone.direction = player->mover.facing;
        cone.tip = 0;
        cone.kinds = SEARCH_MONKEYS;
        cone.range = 80.0f;
        cone.angle = 45.0f * DEGREE;
        cone.height = 20.0f;
        PlayerBody_findCatchTargets(player, cone, 1, 18);
        ninja->sendChildren();
        PlayerEffects_say(&player->effects, VOICE_LINE(44));
        sent = true;
    }
    if (sent) {
        u128 middle;
        if (ninja->getChildrenMiddle(&middle)) {
            u128 goal = ninja->sendPoint;
            if (length(subtract((Vector)middle, (Vector)goal)) < 8.0f) {
                CatchList *targets = targetsOf(player);
                if (targets->count > 0) {
                    Target *target = targets->items[targets->current];
                    if (target) {
                        AimTarget_refresh(target);
                        SearchCone cone;
                        cone.direction = player->mover.facing;
                        cone.tip = goal;
                        cone.kinds = SEARCH_MONKEYS;
                        cone.range = 35.0f;
                        cone.angle = 180.0f * DEGREE;
                        cone.height = 0.0f;
                        /* matching device: as an enum, so that the compiler knows that it is not one of the numbers of the cone. */
                        (CatchKind &)targets->kind = (CatchKind)18;
                        AimList_findTargets(targets, &cone, 1, 1);
                        if (targets->count > 0) {
                            ninja->holdChildren();
                            caught = true;
                            return SimpleCatch_create(player, 0);
                        }
                    }
                }
            }
        }
    }
    return 0;
}

inline NinjaAction::~NinjaAction() {}

inline void NinjaAction::onPutOn()
{
    ninja->selectGadget(0);
    ninja->attachCloth();
    ninja->restoreChildren();
}

inline PlayerState *NinjaAction::chooseAttack()
{
    ninja->findWall();
    return getAttack();
}

/* What the children do does not hurt the player. */
inline s32 NinjaAction::takeHit(Entity *source, s32 shape, const Hit *hit, s32 *answer)
{
    if (source) {
        for (s32 i = 0; i < NINJA_CHILDREN; i++) {
            if (source == ninja->children[i]) {
                *answer = 0;
                return true;
            }
        }
    }
    return false;
}

inline NinjaSpawn::NinjaSpawn(NinjaCostume *worn)
    : PlayerState(NAME16("SpawnChild"), worn->player), ninja(worn), step(&NinjaSpawn::begin), updatesLeft(0)
{
}

inline NinjaGlide::NinjaGlide(NinjaCostume *worn) : PlayerState(GLIDE.name, worn->player), ninja(worn), step(&NinjaGlide::begin)
{
    CLEAR_TWEEN(turn);
}

/* matching device: from here to NinjaGlide::beginFall the functions stand in front of getAttack, and NinjaStandSwing::updateMotion and
 * NinjaGlide::beginFall not where the executable has them. The order decides where the constants of all these functions lie. */

/* The turns of the player end. */
inline NinjaStandSwing::~NinjaStandSwing()
{
    HOLD_TWEEN(body->mover.turn, 0.0f);
}

inline PlayerState *NinjaStandSwing::updateMotion()
{
    PlayerBody *player = this->body;
    if (--updatesToTrail == 0) {
        updatesToTrail = updatesOf(8.499998f);
        Swing_renewSerial(&swing);
        swing.trail.started = false;
        swing.trail.startFrame = 0.0f;
        PlayerEffects_playSoundAtBody(&player->effects, "COM3_KUNAI_Swing");
    }
    if (Tween_getPart(&slide, slide.time) < 1.0f) {
        f32 length = Tween_update(&slide);
        Vector way = scale((Vector &)slideDirection, length);
        u128 velocity = withY(bits(scale(way, player->frameRate)), 0.0f);
        HOLD_TWEEN(player->mover.velocity.flat, velocity);
    }
    return 0;
}

/* matching device: emits nothing, but keeps `other` in its register until `value` is used. */
static inline f32 keptWith(f32 value, f32 other)
{
    asm("" : "=f"(value) : "0"(value), "f"(other));
    return value;
}

/* The faster the player runs, the farther the slide: 15 times the way of one update and a little more. */
/* matching device: two stores as enums, so that the compiler can move them past the other numbers. */
enum TrackState { TRACK_RUNS = 1 };

inline void NinjaStandSwing::beginMotion()
{
    PlainMotionClip motion;
    PlainMotionPart part;
    PlayerBody *player = this->body;
    f32 speed = length((Vector)player->mover.velocity.flat.value) * player->frameTime;
    /* matching device: START_TWEEN and TURN_TRACK written out, in this order. */
    f32 turnSeconds = 0.8f;
    f32 none = 0.0f;
    f32 slideSeconds = 0.4f;
    (TrackState &)player->mover.turn.way = TRACK_RUNS;
    slide.value = none;
    slide.start = none;
    slide.time = none;
    (PlayerAction &)player->action = ACTION_PERFORM;
    slide.duration = slideSeconds;
    player->lookParts = 0;
    slideDirection = swing.direction;
    slide.time = lesser(none, slideSeconds);
    slide.end = (speed + 0.15f) * 15.0f;
    slide.curve = easeInOutEarly;
    f32 kept = keptWith(turnSeconds, none);
    f32 time = lesser(none, turnSeconds);
    player->mover.turn.end = 1080.0f * DEGREE;
    player->mover.turn.start = player->mover.turn.value;
    player->mover.turn.time = time;
    player->mover.turn.duration = kept;
    player->mover.turn.curve = easeInOutEarly;
    updatesToTrail = updatesOf(6.4999986f);
    MotionPart_constructFromFrame(&part, 1.0f, 6.0f);
    playerMotion_make(&motion, "atk_s_01", &part);
    MotionPlayer *started = MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 3, 1.0f);
    started->newest->tracks[0].once = 1;
    childHitFrom = 13.0f;
    childHitTo = 20.1f;
}

inline WallRunCamera::~WallRunCamera() {}

/* The turns of the model end. The same wall is not used again at once. */
inline NinjaWallRun::~NinjaWallRun()
{
    Mover_reset(&body->mover);
    ninja->wallUpdates = updatesOf(0.499999f);
}

inline PlayerState *NinjaWallRun::update() { return (this->*step)(); }

/* The camera moves away to the side while the player runs. What each number does is not known. */
inline void WallRunCamera::aim(FollowCamera *camera)
{
    CameraSettings &settings = camera->settings;
    if (action->step == &NinjaWallRun::run) {
        camera->settings.heightRate = camera->settings.lookRate = 0.3f;
        camera->settings.distance = 65.0f;
        camera->settings.distanceRate = 0.2f;
        camera->settings.lookHeight = 10.0f;
        camera->settings.height = 30.0f;
        camera->settings.lookRate2 = 1.5f;
        camera->settings.heightRate2 = 2.0f;
        f32 &time = action->cameraTime;
        time -= game_pictureTime;
        if (time <= 0.0f) {
            camera->settings.roll = 0.0f;
            camera->settings.rollRate = game_pictureTime * 90.0f;
        }
    } else if (action->step == &NinjaWallRun::run) {
        settings.distanceRate = game_pictureTime * 30.0f;
        settings.roll = 0.0f;
        settings.distance = 55.0f;
        settings.rollRate = game_pictureTime * 60.0f;
    }
}

inline NinjaSpawn::~NinjaSpawn()
{
    if (ninjaSword)
        ModelHolder_setShown(ninjaSword, true);
}

inline PlayerState *NinjaSpawn::update() { return (this->*step)(); }

/* It lasts 40.5 frames; the children are there at once. */
inline PlayerState *NinjaSpawn::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = STATE_KEEPS_LANDING;
    player->action = ACTION_PERFORM;
    PlayerBody_startSlide(player, -234.0f);
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "atk_s_02");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 0, 1.0f)->newest->tracks[0].once = 1;
    updatesLeft = updatesOf(40.499996f);
    PlayerBody_startSlide(player, -156.0f);
    player->mover.turn.way = ANGLE_AS_GIVEN;
    NinjaSword *sword = ninjaSword;
    RUN_TRACK(player->mover.turn, 0.0f, 1080.0f * DEGREE, 0.6f, easeInOutEarly);
    ModelHolder_setShown(sword, false);
    PlayerEffects_playSound(&player->effects, "COM3_Split");
    PlayerEffects_say(&player->effects, VOICE_LINE(46));
    EffectHandle smoke;
    PlayerEffects_playAtJoint(&player->effects, &smoke, 1, "fx_pl_nin_smoke1", 1.0f);
    EffectAnchor *anchor = EffectHandle_following(&smoke);
    anchor->unknown_04 = 0;
    anchor->frames = 30;
    for (s32 i = 0; i < NINJA_CHILDREN; i++)
        ninja->createChild(i, false, false);
    step = &NinjaSpawn::run;
    return PlayerState_updateAll(this);
}

inline PlayerState *NinjaSpawn::run()
{
    PlayerBody *player = this->body;
    if (--updatesLeft == 0) {
        f32 turn = -180.0f * DEGREE;
        Mover_turnToCamera(&player->mover, 600.0f * DEGREE, turn);
        return PlayerStand_create(player, 8);
    }
    return 0;
}

/* The cloth folds in 20 frames. */
static inline void fold(NinjaCloth *cloth)
{
    VectorTween_start(&cloth->place.scale.flat, 0, easeOut, game_pictureTime * 20.0f);
    RUN_TRACK(cloth->place.scale.height, 1.5f, 0.0f, game_pictureTime * 20.0f, easeOut);
}

inline NinjaGlide::~NinjaGlide()
{
    PlayerBody *player = this->body;
    NinjaCloth *cloth = ninja->cloth();
    player->mover.shift = makeVec(0.0f, 0.0f, 0.0f, 0.0f);
    HOLD_TWEEN(player->mover.lean, valueOf(0.0f));
    HOLD_TWEEN(player->mover.tilt, 0.0f);
    if (cloth)
        fold(cloth);
    if (ninjaSword)
        ModelHolder_setShown(ninjaSword, true);
    firstChainOf(player)->active = true;
    /* matching device: the store of a bool, so that the compiler may move it. */
    (bool &)player->gliding = false;
}

inline PlayerState *NinjaGlide::update() { return (this->*step)(); }

/* The sword is put away and the muffler hangs still. The player sinks with 36 units per second and keeps 0.3 of the speed. */
inline PlayerState *NinjaGlide::begin()
{
    PlayerBody *player = this->body;
    NinjaSword *sword = ninjaSword;
    player->stateFlags = STATE_NO_GADGET | STATE_NO_FALL | STATE_KEEPS_LANDING;
    player->action = ACTION_JUMP;
    ModelHolder_setShown(sword, false);
    firstChainOf(player)->active = false;
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "wal_s_land1");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 0, 1.0f)->newest->tracks[0].once = 1;
    u128 velocity = withY(player->mover.velocity.flat.value, player->mover.velocity.height.value);
    velocity = bits(scale((Vector)velocity, 0.3f));
    throwPlayer(player, withY(velocity, -36.0f));
    PlayerEffects_playSound(&player->effects, "COM3_Glide_Cloth_Open");
    step = &NinjaGlide::open;
    return PlayerState_updateAll(this);
}

/* When the motion is over the cloth unfolds in 12 frames. */
inline PlayerState *NinjaGlide::open()
{
    PlayerBody *player = this->body;
    steer();
    if (PlayerBody_isMotionOver(player)) {
        PlainMotionClip motion;
        playerMotion_makeWhole(&motion, "gld_s_01");
        s32 blendFrames = (s32)randomRange(3.0f, 10.0f);
        MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, blendFrames, 1.0f);
        NinjaCloth *cloth = ninja->cloth();
#ifndef VERSION_SCPS_15096
        /* matching device: one more instruction. The compiler then no longer moves instructions between the parts of this function. */
        asm("" : "+r"(cloth));
#endif
        VectorTween *width = &cloth->place.scale.flat;
        u128 size = (u128)simd_Vector_make(1.0f, 0.0f, 1.0f, 0.0f);
        cloth->place.scale.flat.value = 0;
        VectorTween_start(width, size, easeOut, game_pictureTime * 12.0f);
        RUN_TRACK(cloth->place.scale.height, 1.0f, 2.0f, game_pictureTime * 40.0f, easeBump);
        RUN_TRACK(cloth->place.offset.height, 0.0f, -5.0f, game_pictureTime * 40.0f, easeBump);
        ninja->cloth()->setOpen(true);
        if (PlayerBody_isBelowTakeOff(player))
            step = &NinjaGlide::beginFall;
        else
            step = &NinjaGlide::beginRise;
        return PlayerState_updateAll(this);
    }
    return 0;
}

inline PlayerState *NinjaGlide::beginRise()
{
    PlayerState_setInner(this, FlyerRising_create(body, 3));
    f32 end = randomRange(-40.0f * DEGREE, -80.0f * DEGREE);
    f32 seconds = randomRange(game_pictureTime * 20.0f, game_pictureTime * 40.0f);
    RUN_OWN_TRACK(turn, 120.0f * DEGREE, end, seconds, easeBump);
    step = &NinjaGlide::rise;
    return PlayerState_updateAll(this);
}

inline PlayerState *NinjaGlide::rise()
{
    if (innerChanged) {
        step = &NinjaGlide::beginFall;
        return PlayerState_updateAll(this);
    }
    return steer();
}

inline PlayerState *NinjaGlide::fall()
{
    PlayerState *next = playerState_createHolding(body);
    if (!next)
        return steer();
    return next;
}

/* The point on the ground below the player, the first field of what the test of the ground has found. */
#define GROUND_POINT(player) ((Vector)(player)->ground.point)

/* Begins to turn an angle. */
static inline void turnTo(AngleTween &track, f32 to, f32 seconds, TweenCurve curve)
{
    TURN_TRACK(track, to, seconds, curve);
}

/* The player leans to where the stick points. The glide ends when the button is let go or the ground is nearer than 1 unit. */
inline PlayerState *NinjaGlide::steer()
{
    PlayerBody *player = this->body;
    player->mover.shift = (u128)makeVec(0.0f, 14.0f, 0.0f, 0.0f);
    Tween_update(&turn);
    if (!(Tween_getPart(&turn, turn.time) < 0.75f) && Tween_getPart(&turn, turn.time) == 1.0f)
        ninja->cloth()->setOpen(true);
    if (PlayerBody_hasInput(player, INPUT_MOVE)) {
        u128 stick = PlayerBody_getLeftDirection(player);
        u128 facing = player->mover.facing;
        bool left = yOf(cross((Vector)stick, (Vector)facing)) < 0.0f;
        f32 angle = left ? -50.0f * DEGREE : 50.0f * DEGREE;
        TURN_TRACK(player->mover.lean, angle, 1.5f, easeLinear);
        u128 aside = (u128)makeVec(zOf(stick), 0.0f, -xOf(stick), 0.0f);
        bool ahead = yOf(cross((Vector)aside, (Vector)facing)) < 0.0f;
        f32 pitch = ahead ? 15.0f * DEGREE : -80.0f * DEGREE;
        TURN_TRACK(player->mover.tilt, pitch, 1.2f, easeLinear);
    } else {
        TURN_TRACK(player->mover.lean, 0.0f, 1.0f, easeLinear);
        TURN_TRACK(player->mover.tilt, 0.0f, 0.8f, easeLinear);
    }
    PlayerState *now = inner;
    if (now && differentName(now->name, FLYER_RISING.name) && differentName(now->name, FLYER_FALLING.name)) {
        NinjaCloth *cloth = ninja->cloth();
        if (cloth)
            fold(cloth);
    }
    if (!PlayerBody_hasInput(player, INPUT_JUMP_HELD)
        || yOf(subtract((Vector)placeOf(player), GROUND_POINT(player))) < 1.0f) {
        step = &NinjaGlide::close;
        return PlayerState_updateAll(this);
    }
    return 0;
}

/* The cloth folds; the player keeps 0.7 of the speed and sinks with 12 units per second. */
inline PlayerState *NinjaGlide::close()
{
    PlayerBody *player = this->body;
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "wal_s_land1");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 5, 1.0f)->newest->tracks[0].once = 1;
    u128 velocity = withY(player->mover.velocity.flat.value, player->mover.velocity.height.value);
    velocity = bits(scale((Vector)velocity, 0.7f));
    throwPlayer(player, withY(velocity, -12.0f));
    NinjaCloth *cloth = ninja->cloth();
    /* matching device: fold() written out, because the next step is set in the middle of it. */
    VectorTween_start(&cloth->place.scale.flat, 0, easeOut, game_pictureTime * 20.0f);
    step = &NinjaGlide::leave;
    RUN_TRACK(cloth->place.scale.height, 1.5f, 0.0f, game_pictureTime * 20.0f, easeOut);
    return PlayerState_updateAll(this);
}

inline PlayerState *NinjaGlide::leave()
{
    PlayerBody *player = this->body;
    player->mover.shift = (u128)makeVec(0.0f, 6.0f, 0.0f, 0.0f);
    if (PlayerBody_isMotionOver(player))
        return PlayerFall_create(player, true, valueOf(0.5f), -12.0f);
    return 0;
}

/* The motion of the cloth has the name of its model. */
inline void NinjaCloth::setOpen(u8 opens)
{
    if (opens) {
        if (!open) {
            PlainMotionClip motion;
            /* matching device: the name has 16 bytes more on the stack; what they were for is not known. */
            struct { simd::Octaword text; u128 unused; } name;
            name.text = model->object->name;
            PlainMotionPart part;
            MotionPart_construct(&part, opens);
            MotionClip_construct(&motion, &name.text, &part);
            MotionPlayer_queueMotion(MotionPlayer_clearQueue(((ModelMotion *)model->entries)->layers), &motion, 5, 2.0f);
            open = true;
        }
    } else {
        open = false;
        ((ModelMotion *)model->entries)->layers->current->speed = 0.0f;
    }
}

inline PlayerState *NinjaGlide::beginFall()
{
    PlayerState_setInner(this, FlyerFalling_create(body, 3));
    step = &NinjaGlide::fall;
    return PlayerState_updateAll(this);
}

/* The player is in the air and does not rise fast. */
static inline s32 mayRunOnWall(PlayerBody *player)
{
    s32 result = false;
    if (PlayerBody_isInAir(player) && player->mover.velocity.height.value < 36.0f)
        result = true;
    return result;
}

static inline s32 countChildren(NinjaCostume *ninja)
{
    s32 count = 0;
    for (s32 i = 0; i < NINJA_CHILDREN; i++)
        count += ninja->children[i] != 0;
    return count;
}

static inline bool canRunOnWall(NinjaCostume *ninja)
{
    s32 falling = mayRunOnWall(ninja->player);
    return falling && ninja->wallUpdates > 0;
}

static inline bool canMakeChildren(NinjaCostume *ninja)
{
    s32 count = countChildren(ninja);
    return count < NINJA_CHILDREN && !PlayerBody_isInAir(ninja->player) && ninja->player->sticks->rightTurns >= 8;
}

/*
 * The attack that the player asks for. A run along a wall begins by itself as soon as the player touches one in the air.
 *
 * Eight pushes of the right stick make the children, if one of them is missing.
 */
inline PlayerState *NinjaAction::getAttack()
{
    PlayerState *next = 0;
    PlayerState *now = inner;
    s32 same = sameNameAsWord(now->name, WALL_RUNNING.name);
    PlayerBody *player = this->body;
    s32 running = same;
    if (!running) {
        same = canRunOnWall(ninja);
        if (same)
            next = new NinjaWallRun(ninja);
    }
    if (next || running || (player->stateFlags & STATE_NO_GADGET))
        return next;
    if (canMakeChildren(ninja))
        next = new NinjaSpawn(ninja);
    if (Costume_wantsToCatch(ninja) && ninja->areChildrenBack())
        next = NinjaBuster_create(ninja);
    else if (PlayerBody_wantsStandSwing(player) && !sameNameAsWord(now->name, STAND_SWING.name))
        next = NinjaStandSwing_create(ninja);
    else if (PlayerBody_wantsLieSwing(player) && !sameNameAsWord(now->name, LIE_SWING.name))
        next = NinjaLieSwing_create(ninja);
    if (!sameNameAsWord(now->name, JUMP_SWING.name)) {
        if (PlayerBody_wantsJumpSwing(player))
            next = NinjaJumpSwing_create(ninja);
        else if (ninja->wantsToGlide() && !sameNameAsWord(inner->name, GLIDE.name))
            next = new NinjaGlide(ninja);
    }
    return next;
}

/* When the costume is put on again: the children that were there before (they are kept in the saved state). */
inline void NinjaCostume::restoreChildren()
{
    for (s32 i = 0; i < NINJA_CHILDREN; i++) {
        if (player_isChildAlive(1 << i))
            createChild(i, true, false);
    }
}

static inline bool isAway(NinjaChildEntity *child) { return child->mode == CHILD_FLIES || child->mode == CHILD_RETURNS; }

inline s32 NinjaCostume::areChildrenBack()
{
    s32 back = true;
    for (s32 i = 0; i < NINJA_CHILDREN; i++) {
        if (*(children + i) && isAway(*(children + i))) {
            back = false;
            break;
        }
    }
    return back;
}

/* The button for jumps must be held for 0.4 seconds after a jump, for 0.55 seconds after a second jump. */
inline s32 NinjaCostume::wantsToGlide()
{
    s32 held = false;
    s32 jumps = player->air == 2;
    s32 jumpsAgain = player->air == 3;
    if (jumps || jumpsAgain) {
        if (PlayerBody_hasInput(player, INPUT_JUMP_HELD)) {
            held = true;
            f32 limit = jumps ? 0.4f : 0.55f;
            glideWait += game_pictureTime;
            if (glideWait >= limit)
                return true;
        }
    }
    if (!held)
        glideWait = 0.0f;
    return false;
}

#endif
