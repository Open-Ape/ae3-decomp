#ifndef GAME_PLAYER_MAGICIAN_H
#define GAME_PLAYER_MAGICIAN_H

/*
 * The costume of the magician (Genie Dancer): two maracas, and a genie that the right stick moves.
 *
 * What the magician can do; the damage comes from the row of the costume in the table "costumeconfig.exdb":
 *
 *   StandSwing    right stick while standing                                          damage_std1
 *   LieSwing      right stick while lying                                             damage_cr1
 *   JumpSwing     right stick in the air                                              damage_jp1
 *                 each of the three also throws a wave (the shot "mgc_wave")
 *   Dancing       right stick shaken near the genie: the genie dances for 10 seconds, and everybody within 100 units with it
 *   the genie     hits what is near while the right stick moves it                    damage_sp1, for bosses damage_sp2
 *   MonkeyBuster  the button for catching (dress.cpp)
 *
 * The player can jump on the genie like on a cushion.
 *
 * "genie", "djinn", "MajinPipe" and the names of the actions are the original ones, all others are ours. "Updates" are calls of
 * update: 60 or 50 in a second. Frames are those of a motion, 60 in a second.
 */

/* matching device: the destructor of HitSpheres stays a function, as in knight.h. */
#define HIT_SPHERES_ATTRIBUTE __attribute__((noinline))
#include "game/gadgets/slingshot.h"
#include "game/player/costume_base.h"
#include "game/player/stick_counter.h"
#include "game/player/travel_actions.h"
#include "motion_time.h"
#include "random_range.h"
#include "voice_line.h"

struct MagicianCostume;
struct genieEntity;

/* What the genie does. */
enum GenieMode {
    GENIE_APPEARS = 0,              /* out of a cloud */
    GENIE_FLOATS = 1,               /* waits, or follows the stick */
    GENIE_LEAVES = 2,               /* gets smaller until it is gone */
    GENIE_WAITS_TO_DANCE = 3,       /* the player shakes the maracas */
    GENIE_DANCES = 4,
    GENIE_POSES = 5,                /* the end of the dance, with a wave */
    GENIE_JUMPS_AWAY = 6,           /* through an entrance */
    GENIE_IS_AWAY = 7,              /* until the place answers that it comes out */
    GENIE_IS_HIT = 8
};

/* What other objects see of the genie: query("genie") returns it. */
struct GenieLink {
    f32 danceSeconds;               /* 0x04: how long it has danced, up to 10; -1: it does not dance */
    genieEntity *genie;             /* 0x08 */

    GenieLink(genieEntity *owner) : genie(owner) {}
    virtual void setVisible(s32 visible);    /* 0x00 */
    virtual s32 reaches(u128 point);        /* 0x04: the genie dances, and the point is within 100 units */
    virtual void virtual_08();              /* 0x08 */
    virtual void appear();                  /* 0x0C */
    virtual void leave(f32 seconds);        /* 0x10 */
};

struct GenieMover : Mover {
    GenieMover() { Mover_construct(this); }
};

/* The last eight hits, so that one blow counts once. */
struct GenieHits {
    Hit entry[8];
    s32 next;

    GenieHits();
};

struct GenieBody : HitSphere {
    GenieBody() { center = 0; radius = 0.0f; }
};

/* Messages of the stage to the genie, for the entrances through which it travels. */
struct MajinPipe {
    s32 unknown_00, unknown_04;

    MajinPipe();
    ~MajinPipe();
};

/* Where an entrance leads. */
struct GenieWarp {
    u128 entrance, exit;
};

/* The genie. There is at most one (theGenie). */
struct genieEntity : Entity {
    GenieLink link;                 /* 0x58 */
    MagicianCostume *magician;      /* 0x64 */
    ModelHolder *model;             /* 0x68 */
    GenieMover mover;               /* 0x70 */
    Matrix target;                  /* 0x340: "target0": its back (jnt_spin2) */
    GenieBody body;                 /* 0x380: with it the genie hits */
    s64 serial;                     /* 0x3A0: of its hits */
    s32 updatesToSerial;            /* 0x3A8: until the next number, with which it can hit the same enemy again */
    s32 mode;                       /* 0x3AC: GenieMode */
    s32 musicStep;                  /* 0x3B0: 0 the usual music, 1 the music of the dance, 2 it is paused */
    f32 age;                        /* 0x3B4: seconds */
    f32 idle;                       /* 0x3B8: seconds without the stick */
    f32 returnTime;                 /* 0x3BC: seconds until it comes back after GENIE_LEAVES */
    s32 updatesLeft;                /* 0x3C0: of GENIE_POSES */
    s32 updatesToWave;              /* 0x3C4 */
    bool visible;                   /* 0x3C8 */
    bool updated;                   /* 0x3C9: since the last preDraw */
    bool unknown_3CA;
    bool steered;                   /* 0x3CB: the right stick moves it, or did so a moment ago */
    bool pulled;                    /* 0x3CC: it was too far away from the player in this frame */
    bool hasMusic;                  /* 0x3CD */
    s32 steerUpdates;               /* 0x3D0: until steered ends */
    s32 hurtUpdates;                /* 0x3D4: of GENIE_IS_HIT */
    /* matching device: two handles of effects (EffectHandle), written out as numbers because of the constructor. */
    s16 danceEffect, danceEffectSerial;     /* 0x3D8 */
    s16 unknown_3DC, unknown_3DE;
    u128 landing;                   /* 0x3E0: the last point on the ground */
    u128 place;                     /* 0x3F0: where it is; the effect of the dance follows it */
    s32 unknown_400;
    s32 hitStop;                    /* 0x404: updates without moving */
    s32 squashUpdates;              /* 0x408: until it can be used as a cushion again */
    GenieHits hits;                 /* 0x410 */
    s32 unknown_6A0;
    s32 updatesToDance;             /* 0x6A4: it dances only at 0; nothing that is known sets another number */
    MajinPipe pipe;               /* 0x6A8 */
    GenieWarp warp;                 /* 0x6B0 */

    genieEntity(MagicianCostume *owner, u8 follows);     /* genieEntity_construct */
    genieEntity(MagicianCostume *owner, simd::Octaword &name, simd::Octaword &file) __attribute__((always_inline));
    virtual ~genieEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();

    u128 where() const { return withY(mover.position.flat.value, mover.position.height.value); }
    bool isDancing() const { return mode >= GENIE_WAITS_TO_DANCE && mode <= GENIE_POSES; }

    MotionPlayer *getMotionLayer();
    void playMotion(const char *name, s32 blendFrames, s32 repeats, f32 rate);

    void appear(u8 atOnce, u128 from, u128 to, f32 height);
    void appearAhead(u8 atOnce);
    void showAppearing();
    void leave(f32 seconds);
    void remove();

    void prepareDance(u8 on);
    void startDance();
    void updateDance();
    void endDance();

    void startWarp();
    void updateWarp();

    void steer();
    void hitAround();
    void keepNear();
    s32 squash(f32 strength);
    void turnToPlayer(f32 speed);
    s32 findTargets();
    s32 collide();
    void fall();
};                                  /* 0x6D0 */

/* The two maracas (model "mgc_mrc"). The first one is the model of the gadget itself. */
struct MagicianMaracas : Gadget {
    GadgetModel second;                   /* 0x80: in the left hand */
    HitSpheres ends;                /* 0xB4: one at each maraca */

    /* matching device: the constructor stays a function. */
    MagicianMaracas(PlayerBody *owner) __attribute__((noinline));
    virtual ~MagicianMaracas();
    virtual void onSelect();
    virtual void attach();
    virtual void onUpdate();
    virtual void setModelVisible(bool visible);

    void placeEnds();
} __attribute__((aligned(16)));                                  /* 0xD0 */

struct MagicianCostume : Costume {
    ModelList body;                 /* 0x30 */
    StickCounter shake;             /* 0x40: for how long the stick is shaken */
    s32 updatesToSteer;             /* 0x80: until the stick moves the genie */
    bool swinging;                  /* 0x84: the player swings the maracas */

    MagicianCostume(PlayerBody *owner);
    virtual ~MagicianCostume();

    void attachCloth();
    void checkStick() __attribute__((noinline));
    void clearShake()
    {
        shake.value = 0.0f;
        shake.reset();
    }
};                                  /* 0x90 */

struct MagicianAction : CostumeAction {
    MagicianCostume *magician;      /* 0x38: the same as costume */
    s32 bounceWait;                 /* 0x3C: updates until the genie throws the player up again */
    s32 updatesToGenie;             /* 0x40: until the genie appears for the first time */

    MagicianAction(PlayerBody *owner, MagicianCostume *worn);
    virtual ~MagicianAction();
    virtual void onPutOn();
    virtual PlayerState *chooseAttack();

    PlayerState *getAttack();
};                                  /* 0x50 */

/* The three swings. Each one throws a wave when updatesToWave is over. */
struct MagicianStandSwing : SwingAction {
    MagicianCostume *magician;      /* 0x168 */
    s32 updatesToWave;              /* 0x16C */

    MagicianStandSwing(MagicianCostume *worn);
    virtual ~MagicianStandSwing();
    virtual void beginSwing();
    virtual PlayerState *updateSwing();
};                                  /* 0x170 */

struct MagicianLieSwing : SwingAction {
    MagicianCostume *magician;
    s32 updatesToWave;

    MagicianLieSwing(MagicianCostume *worn);
    virtual ~MagicianLieSwing();
    virtual void beginSwing();
    virtual PlayerState *updateSwing();
};

struct MagicianJumpSwing : SwingAction {
    MagicianCostume *magician;
    s32 updatesToWave;

    MagicianJumpSwing(MagicianCostume *worn);
    virtual ~MagicianJumpSwing();
    virtual void beginSwing();
    virtual PlayerState *updateSwing();
    virtual PlayerState *land();
};

/*
 * The player calls the genie to dance:
 *
 *   begin    the motion of shaking
 *   shake    for half a second; it ends when the stick stands still for 0.1 seconds
 *   call     the genie begins to dance
 *   finish   until the motion is over
 */
struct MagicianDance : PlayerState {
    MagicianCostume *magician;              /* 0x2C */
    PlayerState *(MagicianDance::*step)();  /* 0x30 */
    f32 quietTime;                          /* 0x38: seconds without the stick */
    u32 updates;                            /* 0x3C: each 16th one makes a sound */

    MagicianDance(MagicianCostume *worn);
    virtual ~MagicianDance();
    virtual PlayerState *update();

    PlayerState *begin();
    PlayerState *shake();
    PlayerState *call();
    PlayerState *finish();
};                                  /* 0x40 */

extern "C" const char WAVE_SHOT[];  /* the row of the wave in w_bullet.exdb */

/* The wave from a maraca: the shot "mgc_wave" of the table w_bullet.exdb, which has its strength, speed and reach. */
struct BulletEntity_mgc_wave : BulletEntity {
    MagicianCostume *magician;      /* 0x80 */

    BulletEntity_mgc_wave(MagicianCostume *worn, u128 position, u128 direction)
        : BulletEntity(WAVE_SHOT, 0, position, direction), magician(worn)
    {
    }
    virtual ~BulletEntity_mgc_wave() throw() {}
    /* These three belong to BulletEntity; the magician is the first file in which the compiler puts them out. */
    virtual void onHitWall(u128 movement, Vector normal);
    virtual void onHitObject(Vector, Vector) {}
    virtual void onGone() {}
};                                  /* 0x90 */

extern "C" {
CostumeAction *MagicianCostume_create(PlayerBody *player);
PlayerState *MagicianStandSwing_create(MagicianCostume *magician);
PlayerState *MagicianDance_create(MagicianCostume *magician);
Entity *BulletEntity_mgc_wave_create(MagicianCostume *magician, u128 position, u128 direction);
/* Makes the genie. `follows`: it is there at once, without appearing. False if there is one already. */
s32 genieEntity_create(MagicianCostume *magician, u8 follows);
genieEntity *getGenie();

extern MagicianMaracas *theMaracas; /* while the costume is worn, else 0 */
extern genieEntity *theGenie;       /* 0: there is none */
extern const f32 danceReach;        /* 100 units */
extern const char SHAKE_SOUND[];    /* the sound of a maraca */
extern const f32 danceSeconds[1];   /* 0.5: so long the stick must be shaken */
}

/* What the functions of the magician call. */

/* Shapes that a query has found. */
struct FoundShape {
    Entity *entity;
    s32 shape;
};

struct FoundShapes {
    FoundShape *items;
    s32 count;
} __attribute__((aligned(16)));

struct ColorStep;

/* The same functions as in the player's own headers, with other types of the arguments. */
s32 playerFile_hasPart(const simd::Octaword *name, s32 from, const char *text) asm("playerFile_hasPart");  /* the text stands in the name at this place */
void ModelNode_update(GadgetModel *) asm("ModelNode_update");                        /* moves the motion of the model on */
s32 ModelNode_isShown(GadgetModel *) asm("ModelNode_isShown");                         /* is it visible? */
s32 ModelNode_findJoint(GadgetModel *, const char *bone) asm("ModelNode_findJoint");       /* number of a bone */
Matrix *ModelNode_getWorldJoint(Matrix *out, GadgetModel *, s32 bone) asm("ModelNode_getWorldJoint");  /* the matrix of a bone in the world */
void player_setChildAlive(s32 bits, u8 on) asm("player_setChildAlive");         /* which helpers a costume has */

extern "C" {
/* Shapes */
void FoundObjects_constructInSphere(FoundShapes *found, u128 center, f32 radius, const Entity *ignored, s32 kinds);
void EntityHitList_destruct(FoundShapes *found);
void collision_addSphere(s32 kinds, u128 center, f32 radius, Entity *owner, s32 shape);    /* enters a sphere that can be hit */
void HitList_deleteOfAttacker(HitList *, Entity *source);      /* deletes the hits of an object */
void Entity_kill(Entity *);
Entity *getPlayer();

s32 StickCounter_getLevel(const StickCounter *);            /* the level that is reached, -1: none */
const ColorStep *colorFlash_getWhiteKeys();                   /* the colors of a hit */
void boss_ColorFlash_start(void *colors, const ColorStep *steps, f32 speed, f32 strength);
void screenDarkness_start(f32 seconds, f32 strength);      /* the picture gets brighter for a moment */
/* Models */
void gadget_playPopSound(GadgetModel *);                        /* a flash */

/* Motions and files */
MotionPlayer *MotionPlayer_clearQueue(MotionPlayer *);        /* to start a new motion on this layer */
s32 MotionPlayer_isOver(MotionPlayer *);                  /* the motion is over */
simd::Octaword *playerFile_setPart(simd::Octaword *name, s32 from, const char *text, s32);

/* Moving */
void Mover_steerTo(Mover *, u128 goal, f32 keep, f32 push); /* velocity = velocity * keep + direction to the goal * push */
s32 Mover_collideWithWalls(Mover *, u128 *step, u128 offset, f32 radius);
s32 PointTween_keepAway(Mover *, u128 point, f32 radius);     /* not nearer to the point than radius; true: it was nearer */
void PointTween_throwTo(Mover *, u128 from, u128 to, f32 seconds, f32 height);  /* jumps from one place to another */
void Heading_stop(u128 *facing);                   /* looks to where it goes, probably */

/* The world */
void LineHit_constructThick(LineHit *, u128 from, u128 to, s32, s32, u8, f32 radius);
void playerDebug_addSphere(s32 color, u128 middle, f32 radius, s32);
s32 isSlingshot(Entity *);                        /* the object cannot hurt the genie; what it is is not known */
s32 boss_HitHistory_isNew(GenieHits *, const Hit *);        /* the hit is a new one */

/* Entrances */
s32 MajinPipe_takeInhale(MajinPipe *, GenieWarp *);      /* the genie stands at one: gives the two places */
void MajinPipe_sendWarpin(MajinPipe *);                  /* it has gone in */
s32 MajinPipe_takeWarpout(MajinPipe *);                   /* it can come out */

/* Sound and picture */
void sound_play(const simd::Octaword *sound);
void cameraPunch_start(f32, f32, f32);                  /* a series of colors for the picture, probably */
f32 music_getGenieDanceTime();                                /* the time of the music, seconds */
s32 playDemo_isRunning();                                /* a scene plays, probably */
extern u8 preference_disable_bgm;
extern const s32 D_006499C0;                        /* the song that the player has chosen, probably: 0 to 3 */
s32 PlayerBody_hasMusic(PlayerBody *, s32 costume);
void PlayerBody_updateMusic(PlayerBody *);

/* The saved state */
s32 player_isChildAlive(s32 bits);
}

/* matching device: effects_playAlong and effects_playScaled with whole numbers of 128 bits. */
typedef EffectNumber *StartEffect(EffectNumber *result, const simd::Octaword *effect, u128 position, u128 size, u128 direction);
#define startEffect ((StartEffect *)effects_playAlong)
typedef EffectNumber *StartEffectSized(EffectNumber *result, const simd::Octaword *effect, u128 position, u128 size);
#define startEffectSized ((StartEffectSized *)effects_playScaled)

/* The 128 bits of a vector that was just computed, and the way back.
   matching device: the compiler cannot cast the result of an inline function between these types directly. */
static inline u128 bits(const Vector &v) { return (u128)v; }
static inline Vector asVector(const u128 &v) { return (Vector)v; }

/* A vector as a position: its fourth number becomes 1. */
static inline u128 asPosition(u128 v)
{
    VectorWords high;
    __asm__("ppacw %0,%1,%2" : "=r"(high) : "r"(1.0f), "r"(v));
    high = __builtin_mips5900_prot3w(high);
    return (u128)__builtin_mips5900_pcpyld((VectorHalves)high, (VectorHalves)v);
}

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

/* The place of the genie, read as the other files do it. */
static inline u128 placeOfGenie(const genieEntity *genie)
{
    f32 height = genie->mover.position.height.value;
    return Vector_withHeight(genie->mover.position.flat.value, height);
}

/* The motions of the genie, by layer. */
static inline MotionPlayer *layersOf(ModelHolder *model) { return ((ModelMotion *)model->model->entries)->layers; }

/* Texts of actions. */
extern const Name16 DANCING, STAND_SWING, LIE_SWING, JUMP_SWING, GENIE, MAJIN_PIPE, ITEM_CATCHER;

/* The rest of this file is the functions that the original had inside the classes. */


/* Makes an object at a place that is there already. */
inline void *operator new(__SIZE_TYPE__, void *place) { return place; }

/* Room for a name. */
struct NameSpace {
    u128 words[2];
    simd::Octaword &get() { return *(simd::Octaword *)words; }
};

inline MagicianMaracas::MagicianMaracas(PlayerBody *owner)
    : Gadget(simd::Octaword(gadget_getModelName("mgc_mrc")), owner, GADGET_COSTUME), ends(2)
{
    /* matching device: room for the second name, which is not a name for the compiler, so that it does not get the place of the
     * first one. Its address stays in s3, and the empty statement puts the address behind the text in the next call. */
    NameSpace room;
    register simd::Octaword *other asm("s3") = &room.get();
    theMaracas = this;
    Model_createSimulations(model->object);
    asm("" : "+r"(other));
    new (other) simd::Octaword(gadget_getModelName("mgc_mrc"));
    ModelNode_load(&second, other, other, 1);
    Model_createSimulations(second.object);
}

inline MagicianMaracas::~MagicianMaracas()
{
    theMaracas = 0;
}

inline void MagicianMaracas::onSelect() {}

inline void MagicianMaracas::onUpdate()
{
    GadgetModel *left = &second;
    Animator *animator = model->object->animator;
    if (animator->followers)
        Animator_updateSimulations(animator);
    animator = second.object->animator;
    if (animator->followers)
        Animator_updateSimulations(animator);
    ModelNode_update(left);
}

/* The one in the left hand flashes when it comes or goes. */
inline void MagicianMaracas::setModelVisible(bool visible)
{
    GadgetModel *right = model;
    bool shown = visible;
    GadgetModel *left = &second;
    ModelNode_setShown(right, shown);
    if (ModelNode_isShown(left) != shown) {
        ModelNode_setShown(left, shown);
        gadget_playPopSound(left);
    }
}

inline void GenieLink::setVisible(s32 visible) { (u8 &)genie->visible = visible; }

inline s32 GenieLink::reaches(u128 point)
{
    Vector way = subtract((Vector)point, (Vector)placeOfGenie(genie));
    s32 near = false;
    Vector square = __builtin_mips5900_vmul(15, way, way, way);
    if (danceSeconds >= 0.0f) {
        square = __builtin_mips5900_vaddbc(11, square, square, 2, square);
        square = __builtin_mips5900_vaddbc(15, square, square, 4, square);
        /* matching device: the reach is read after the sum and before the root. */
        asm volatile("" : "+j"(square));
        f32 reach = *(const volatile f32 *)&danceReach;
        asm volatile("" : "+j"(square));
        if (__builtin_sqrtf(getX(square)) <= reach)
            near = true;
    }
    return near;
}

inline void GenieLink::virtual_08() {}
inline void GenieLink::appear() { genie->appearAhead(false); }
inline void GenieLink::leave(f32 seconds) { genie->leave(seconds); }

inline genieEntity::~genieEntity() throw()
{
    if (model)
        delete model;
}

/* The parts that other objects can ask for. As "item_chatcher" the genie collects things for the player. */
inline void *genieEntity::query(u128 part)
{
    if (sameNameAsWord(part, GENIE.name))
        return &link;
    if (sameNameAsWord(part, MAJIN_PIPE.name))
        return &pipe;
    u128 catcher = ITEM_CATCHER.name;
    if (sameNameAsWord(part, catcher))
        return getPlayer()->query(catcher);
    return 0;
}

/* The genie comes a moment later (MagicianAction::chooseAttack). */
inline MagicianCostume::MagicianCostume(PlayerBody *owner) : Costume(owner, 1)
{
    shake.value = 0.0f;
    shake.levels = 1;
    shake.levelStart = danceSeconds;
    shake.quietTime = 0.0f;
    shake.pushes = 0;
    shake.sincePush = 0.0f;
    shake.mode = 0;
    shake.direction = 0;
    updatesToSteer = 0;
    swinging = false;
    shake.methods = &StickCounter_table;
    /* matching device: the longest pause is written last. */
    shake.longestPause = 0.55f;
    simd::Octaword name;
    playerFile_makePlayer(&name, COSTUME_MAGICIAN, 0);
    simd::Octaword file = name;
    body.models[0] = loadModel(&file);
    PlayerBody_setHold(owner, 1);
    gadgets.items[0] = new MagicianMaracas(owner);
    attachCloth();
    theGenie = 0;
}

inline MagicianDance::MagicianDance(MagicianCostume *worn)
    : PlayerState(DANCING.name, worn->player), magician(worn), step(&MagicianDance::begin), quietTime(0.0f)
{
}

inline MagicianDance::~MagicianDance()
{
    if (theGenie && theGenie->mode == GENIE_WAITS_TO_DANCE)
        theGenie->prepareDance(false);
}

inline PlayerState *MagicianDance::update() { return (this->*step)(); }

inline PlayerState *MagicianDance::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = STATE_NO_GADGET | STATE_KEEPS_LANDING;
    player->action = ACTION_PERFORM;
    magician->clearShake();
    updates = 0;
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "mjn_w_atk01");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 0, 1.0f);
    step = &MagicianDance::shake;
    return PlayerState_updateAll(this);
}

inline PlayerState *MagicianDance::shake()
{
    PlayerBody *player = this->body;
    PlayerBody_slowDown(player, 0.0f);
    if (theGenie) {
        Vector goal = (Vector)placeOfGenie(theGenie);
        Vector way = subtract(goal, asVector(placeOf(player)));
        way = normalize(asVector(withY(bits(way), 0.0f)));
        Heading_turnTo(&player->mover.facing, (u128)way, 480.0f * DEGREE);
        if (theGenie->mode == GENIE_FLOATS) {
            theGenie->prepareDance(true);
            magician->clearShake();
        }
        StickCounter *stick = &magician->shake;
        if (!(updates & 15))
            PlayerEffects_playSoundAtBody(&player->effects, SHAKE_SOUND);
        ++updates;
        if (StickCounter_getLevel(stick) >= 0) {
            step = &MagicianDance::call;
            return PlayerState_updateAll(this);
        }
        if (PlayerBody_getRightLength(player) > 0.0f)
            quietTime = 0.0f;
        else
            quietTime += game_pictureTime;
        if (quietTime >= 0.1f) {
            if (theGenie && theGenie->mode == GENIE_WAITS_TO_DANCE)
                theGenie->prepareDance(false);
            magician->clearShake();
        } else {
            return 0;
        }
    }
    return PlayerStand_create(player, 8);
}

inline PlayerState *MagicianDance::call()
{
    PlayerBody *player = this->body;
    magician->clearShake();
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "mjn_w_atk02");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 0, 1.0f)->newest->tracks[0].once = 1;
    PlayerEffects_say(&player->effects, VOICE_LINE(46));
    if (theGenie)
        theGenie->startDance();
    step = &MagicianDance::finish;
    return PlayerState_updateAll(this);
}

inline PlayerState *MagicianDance::finish()
{
    PlayerBody *player = this->body;
    if (theGenie && !PlayerBody_isMotionOver(player))
        return 0;
    return PlayerStand_create(player, 8);
}

inline MagicianStandSwing::MagicianStandSwing(MagicianCostume *worn)
    : SwingAction(STAND_SWING.name, worn->player), magician(worn), updatesToWave(0)
{
    swing.brake = 3.0f;
    swing.power = costumeRow()->damageStand[0];
    swing.hitFrom = 22.0f;
    swing.voice = 3;
    swing.hitTo = 34.0f;
    swing.sound = "Mech_MECHBO_Swing";
    swing.hitPoints = theMaracas->ends.spheres;
    swing.noticeReach = 1;
}

inline MagicianStandSwing::~MagicianStandSwing() { magician->swinging = false; }

inline void MagicianStandSwing::beginSwing()
{
    PlayerBody *player = this->body;
    updatesToWave = updatesOf(8.499998f);
    PlainMotionClip motion;
    PlainMotionPart part;
    MotionPart_constructBetweenFrames(&part, 1.5f, 10.0f, 38.0f);
    playerMotion_make(&motion, "atk_w_01", &part);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 3, 1.0f)->newest->tracks[0].once = 1;
    magician->swinging = true;
}

/* The wave starts 6 units in front of the chest. */
inline PlayerState *MagicianStandSwing::updateSwing()
{
    PlayerBody *player = this->body;
    if (--updatesToWave == 0) {
        Vector direction = (Vector)player->mover.facing;
        BulletEntity_mgc_wave_create(magician, bits(add((Vector)player->joints[JOINT_CHEST].position, scale(direction, 6.0f))),
                                     (u128)direction);
    }
    return 0;
}

/* What the genie hits; genieEntity_hitAround makes one. */
struct GenieHit : SphereHit {
    genieEntity *genie;             /* 0x30 */

    GenieHit(genieEntity *owner, s64 serial, f32 power, f32 seconds, const HitSphere *sphere)
        : SphereHit(owner, serial, power, seconds, sphere), genie(owner)
    {
        low = false;
    }
    virtual s32 accepts(Entity *target);
    virtual void onHit(s32) { genie->hitStop = updatesOf(2.4999988f); }
};

inline MagicianAction::MagicianAction(PlayerBody *owner, MagicianCostume *worn)
    : CostumeAction(owner, worn), magician((MagicianCostume *)costume), bounceWait(0)
{
    updatesToGenie = updatesOf(26.499998f);
}

inline MagicianAction::~MagicianAction() {}

inline void MagicianAction::onPutOn()
{
    magician->selectGadget(0);
    if (player_isChildAlive(1))
        genieEntity_create(magician, true);
}

inline PlayerState *MagicianAction::chooseAttack()
{
    if (--updatesToGenie == 0)
        genieEntity_create(magician, false);
    magician->shake.update();
    magician->checkStick();
    if (theGenie)
        theGenie->steer();
    return getAttack();
}

inline MagicianLieSwing::MagicianLieSwing(MagicianCostume *worn)
    : SwingAction(LIE_SWING.name, worn->player), magician(worn), updatesToWave(0)
{
    swing.brake = 2.0f;
    swing.turnSpeed = 0.0f;
    swing.power = costumeRow()->damageCrouch;
    swing.hitFrom = 13.0f;
    swing.hitPoints = theMaracas->ends.spheres;
    swing.voice = 3;
    swing.noticeReach = 3;
    swing.hitTo = 17.0f;
    swing.sound = "Mech_MECHBO_Swing";
    swing.flags = SWING_LIES_AGAIN;
}

inline MagicianJumpSwing::MagicianJumpSwing(MagicianCostume *worn)
    : SwingAction(JUMP_SWING.name, worn->player), magician(worn), updatesToWave(0)
{
    swing.power = costumeRow()->damageJump;
    swing.hitFrom = 13.0f;
    swing.hitTo = 25.0f;
    swing.voice = 3;
    swing.sound = "Mech_MECHBO_Swing";
    swing.hitPoints = theMaracas->ends.spheres;
    swing.noticeReach = 2;
}

/* The number, but not outside of the two limits. */
static inline f32 between(f32 least, f32 value, f32 most) { return lesser(greater(value, least), most); }

static inline bool isRising(PlayerBody *player) { return player->mover.velocity.height.value >= 0.0f; }
static inline bool isFalling(PlayerBody *player) { return !isRising(player); }
static inline bool isShaken(const MagicianCostume *magician) { return magician->shake.pushes >= 4; }
static inline bool canDance(genieEntity *genie) { return genie->updatesToDance <= 0 && !genie->isDancing(); }

/* The feet of the player are within 10 units of the head of the genie. */
static inline s32 isAboveGenie(PlayerBody *player)
{
    Vector head = add((Vector)placeOfGenie(theGenie), (Vector)makeVec(0.0f, 12.0f, 0.0f, 0.0f));
    return length(subtract(head, asVector(placeOf(player)))) < 10.0f;
}

/* The genie throws the player up. The faster the player falls, the higher (`strength` 2.5 to 3.75). */
static inline PlayerState *bounce(PlayerBody *player, f32 power, f32 depth, f32 seconds)
{
    RUN_TRACK(player->mover.offset.height, 0.0f, depth, seconds, easeBump);
    return PlayerJump_create(player, AIR_JUMP, power, 140.0f);
}

/*
 * The attack that the player asks for. In the air the genie can be jumped on: with a jump or, right after one, softly.
 */
inline PlayerState *MagicianAction::getAttack()
{
    PlayerBody *player = this->body;
    if (!(player->stateFlags & STATE_NO_GADGET)) {
        PlayerState *next = 0;
        if (isShaken(magician) && PlayerBody_getRightLength(player) > 0.0f && theGenie && canDance(theGenie)
            && !PlayerBody_isInAir(player)) {
            next = MagicianDance_create(magician);
        } else if (Costume_wantsToCatch(magician)) {
            PlayerEffects_playSoundAtBody(&player->effects, SHAKE_SOUND);
            next = MonkeyBuster_create(magician, PlayerBody_isInAir(player) ? "jp1_w_bst" : "bst_w_01", 0,
                                       (s32)"fx_pl_mgc_genie_dance_wave", 0.1f);
        }
        if (PlayerBody_wantsLieSwing(player))
            next = new MagicianLieSwing(magician);
        else if (PlayerBody_wantsJumpSwing(player))
            next = new MagicianJumpSwing(magician);
        else if (PlayerBody_wantsStandSwing(player))
            next = MagicianStandSwing_create(magician);
        if (next)
            return next;
    }
    --bounceWait;
    if (!theGenie || !PlayerBody_isInAir(player))
        return 0;
    if (!isAboveGenie(player))
        return 0;
    if (bounceWait <= 0 && isFalling(player)) {
        f32 strength = between(2.5f, player->mover.velocity.height.value * -1.75f, 3.75f);
        if (theGenie->squash(strength)) {
            bounceWait = updatesOf(15.499998f);
            playerCamera_findInterface()->virtual_1C(1);
            return bounce(player, strength * 0.5f, strength * -1.25f, strength * 0.08f);
        }
    }
    if (theGenie->squash(1.0f) && isFalling(player)) {
        PlayerBody_startHitStop(player, 2);
        f32 speed = player->mover.velocity.height.value + 1.2f;
        HOLD_TWEEN(player->mover.velocity.height, speed);
        PlainMotionClip first;
        PlainMotionPart part;
        MotionPart_constructBetweenFrames(&part, 1.0f, 1.0f, 5.0f);
        playerMotion_make(&first, "jp1_w", &part);
        MotionPart_constructFromFrame(&part, 1.0f, 10.0f);
        PlainMotionClip second;
        playerMotion_make(&second, "jp2_s", &part);
        MotionPlayer *motions = MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &first, 4, 1.0f);
        motions->newest->tracks[0].once = 1;
        MotionPlayer_queueMotion(motions, &second, 6, 0.6f);
    }
    return 0;
}

/* Whether the genie is there is kept in the saved state, for the next time the costume is put on. */
inline MagicianCostume::~MagicianCostume()
{
    player_setChildAlive(1, theGenie != 0);
    if (theGenie) {
        theGenie->remove();
        theGenie = 0;
    }
}

/* When the stick stays pushed all the way during a swing the genie follows it after 8.5 frames. */
inline void MagicianCostume::checkStick()
{
    if (theGenie) {
        if (swinging && PlayerBody_getRightLength(player) > 0.9f) {
            if (--updatesToSteer == 0)
                theGenie->steered = true;
        } else {
            updatesToSteer = updatesOf(8.499998f);
        }
    }
}

inline MagicianLieSwing::~MagicianLieSwing() { magician->swinging = false; }

inline void MagicianLieSwing::beginSwing()
{
    PlayerBody *player = this->body;
    updatesToWave = updatesOf(8.499998f);
    PlainMotionClip motion;
    PlainMotionPart part;
    MotionPart_constructBetweenFrames(&part, 1.0f, 6.0f, 34.0f);
    playerMotion_make(&motion, "lie_w_atk", &part);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 3, 1.0f)->newest->tracks[0].once = 1;
    magician->swinging = true;
}

inline PlayerState *MagicianLieSwing::updateSwing()
{
    PlayerBody *player = this->body;
    if (--updatesToWave == 0) {
        Vector direction = (Vector)player->mover.facing;
        BulletEntity_mgc_wave_create(magician, bits(add((Vector)player->joints[JOINT_CHEST].position, scale(direction, 6.0f))),
                                     (u128)direction);
    }
    return 0;
}

inline MagicianJumpSwing::~MagicianJumpSwing() { magician->swinging = false; }

inline void MagicianJumpSwing::beginSwing()
{
    this->body->action = ACTION_JUMP;
    MotionPlayer *motions = PlayerBody_getMotionPlayer(this->body);
    /* matching device: the original has room for another motion before this one. */
    PlainMotionClip clips[2];
    PlainMotionClip *motion = &clips[1];
    playerMotion_makeWhole(motion, "jp1_w_atk");
    MotionPlayer_queueMotion(motions, motion, 0, 1.0f)->newest->tracks[0].once = 1;
    magician->swinging = true;
    updatesToWave = updatesOf(9.499998f);
}

/* The wave flies a little downwards. */
inline PlayerState *MagicianJumpSwing::updateSwing()
{
    s32 left = --updatesToWave;
    PlayerBody *player = this->body;
    player->mover.shift = makeVec(0.0f, 3.0f, 0.0f, 0.0f);
    if (left == 0) {
        Vector direction = normalize(asVector(withY(player->mover.facing, -0.1f)));
        BulletEntity_mgc_wave_create(magician, bits(add((Vector)player->joints[JOINT_WAIST].position, scale(direction, 8.0f))),
                                     (u128)direction);
    }
    return 0;
}

inline PlayerState *MagicianJumpSwing::land()
{
    if (!wantsNext())
        return 0;
    return MagicianStandSwing_create(magician);
}

#endif
