#ifndef GAME_BOSSES_BOSS_COMMON_H
#define GAME_BOSSES_BOSS_COMMON_H

/*
 * What all bosses share: events that stop the game, the tables of the bosses, directions and distances, motions without a
 * model, hits, cut-ins, energy, the lamp on the helmet, sound streams and the exploding antenna after a fight.
 *
 * Sources, in the order of the executable:
 *   common_tables.cpp   events for demos; damage, modes, energy and distances by table; throws
 *   common_vectors.cpp  place of the player, directions, turning
 *   common_motion.cpp   motions without a model, the camera that follows one, pushes and slides
 *   common_hits.cpp     genie, player, cameras; hits that a boss deals, shapes that can be hit
 *   common_state.cpp    cut-ins, energy, reaction to hits, palettes, lamp, streams, thrown enemies
 *   common_antenna.cpp  the exploding antenna, and the inline functions of all of these
 */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/entity.h"
#include "game/bosses/boss_base.h"

/* ---- Events: while one runs, the rest of the game waits ------------------------------------------------------------ */

/*
 * Handed to stageCommand_beginModelEvent, the request beginModelEvent of the game. The game calls begin once and then asks in every frame
 * whether the event still runs. Its table of virtual functions: destructor, delete, begin, isRunning.
 */
struct ModelEvent {
    const void **vtable;
    ModelEvent(const void **table) : vtable(table) {}
};

/* The event of a demo before, between or after the fights. The objects of the demos have one and call end. */
struct boss_DemoEvent : ModelEvent {
    WorldMatrix place;      /* 0x10: where the player stands afterwards */
    bool hasPlace;          /* 0x50 */
    bool keepsPlayer;       /* 0x51: isRunning does not let the player go at the end */
    bool runs;              /* 0x52 */

    boss_DemoEvent();
};

/* An event that does nothing but run: boss_beginFlagEvent, boss_endFlagEvent. There is one of it. */
struct boss_FlagEvent {
    const void **vtable;
};

/* ---- The player ---------------------------------------------------------------------------------------------------- */

/* States of the player that the bosses ask for, under the names that the game has for them. */
enum boss_PlayerState {
    PLAYER_DIE = 0xF,
    PLAYER_RIDING = 0x29    /* in a vehicle */
};

/* ---- Tables (exdb files) ------------------------------------------------------------------------------------------- */

/* boss_attack_damage.exdb: what an attack does to the player. */
struct boss_DamageRow {
    simd::Octaword name;    /* of the attack: somersault, ... */
    u128 kind;              /* 0x20: 16-byte name of the kind of hit */
    u8 pad30[0x10];
    f32 power;              /* 0x40 */
    u8 pad44[0x50 - 0x44];
};

/* boss_mode_select.exdb: how likely each attack is. The columns are the attacks a boss can choose from. */
struct boss_ModeRow {
    simd::Octaword name;    /* of the situation: HDMG12, HA20, LA20, ... */
    s32 weight[10];         /* 0x20 */
    u8 pad48[0x50 - 0x48];
};

/* boss_hpTbl.exdb, boss_distance.exdb and b_GenelalFloatTbl.exdb. */
struct boss_FloatRow {
    simd::Octaword name;
    f32 scale;              /* 0x20: boss_FloatTable_findLevel multiplies the values with it */
    f32 value[10];          /* 0x24: limits, the greatest first */
    u8 pad4C[4];
};

struct boss_DamageTable;
struct boss_ModeTable;
struct boss_FloatTable;

/* A throw under constant gravity. */
struct boss_Throw {
    f32 start;              /* 0x00: height at the beginning */
    f32 end;                /* 0x04: height where it lands */
    f32 time;               /* 0x08: seconds */
    f32 peak;               /* 0x0C: greatest height */
    f32 gravity;            /* 0x10: units per second squared; 98 where the bosses set it */
    f32 speed;              /* 0x14: upward, at the beginning */
};

/* Which two fields boss_Throw_solve fills in from the others. Nobody uses the first one. */
enum boss_ThrowUnknown {
    THROW_START_AND_SPEED = 0,
    THROW_PEAK_AND_SPEED = 1,
    THROW_TIME_AND_SPEED = 2
};

/* ---- Motions without a model ---------------------------------------------------------------------------------------- */

/* Position, rotation (a quaternion) and scale of one track at one time. */
struct boss_MotionKey {
    u128 position, rotation, scale;
};

/* Plays a motion of the stage without a model: for cameras, lights and things that follow a path. */
struct boss_Motion {
    simd::Octaword name;    /* of the motion */
    bool ended;             /* 0x20: the end was reached in this frame; the time began again */
    f32 time;               /* 0x24: seconds */
};

/* Moves the camera along a motion, or along a list of them one after the other (boss::Util::MotionCamera). The demos of the
 * bosses create it; it sets the camera until boss_Util_MotionCamera_remove. */
struct boss_Util_MotionCamera : Entity {
    u8 pad58[0x60 - 0x58];
    boss_Motion motion;     /* 0x60 */
    WorldMatrix place;      /* 0x90: where the motions stand in the world */
    s32 track;              /* 0xD0: the track of the motion that the camera follows */
    bool ended;             /* 0xD4: the last motion is over */
    bool advanced;          /* 0xD5: the next motion began in this frame */
    bool usesZoom;          /* 0xD6: the scale of the track is the zoom of the camera */
    const char **motions;   /* 0xD8: the names, or 0 with a single motion */
    s32 count;              /* 0xDC */
    s32 index;              /* 0xE0 */

    boss_Util_MotionCamera();   /* not defined: boss_Util_MotionCamera_construct and _constructOne */
    virtual ~boss_Util_MotionCamera() throw();
    virtual void update();
};

/* sizeof is 0xF0. */

/* Parts of a boss (boss_Part) that bosses add to their list or call themselves. Their tables: update, an empty one, destructor,
 * delete. */

/* A push that runs out: after a hit a boss slides back and slows down. */
struct boss_Push {
    const void **vtable;
    f32 time;               /* 0x04: seconds left */
    simd::Vector direction; /* 0x10 */
    simd::Vector step;      /* 0x20: the way of this frame; the owner adds it to its position */
    WorldMatrix turn;       /* 0x30: no rotation again when time is over */
    f32 speed;              /* 0x70: units per second */
};

/* A number that moves to its target at a constant speed. */
struct boss_FloatSlide {
    const void **vtable;
    f32 value;              /* 0x04 */
    f32 time;               /* 0x08: seconds left */
    f32 target;             /* 0x0C */
    f32 speed;              /* 0x10: per second */
};

/* The same for a position. */
struct boss_VectorSlide {
    const void **vtable;
    simd::Vector value;     /* 0x10 */
    f32 time;               /* 0x20: seconds left */
    simd::Vector target;    /* 0x30 */
    simd::Vector speed;     /* 0x40: per second */
};

/* ---- Hits ----------------------------------------------------------------------------------------------------------- */

enum boss_HitShape {
    HIT_POINT = 0,
    HIT_CAPSULE = 1,        /* a line with a radius */
    HIT_SPHERE = 2,
    HIT_LINE = 3
};

extern "C" s64 D_006A2F28;      /* counts the blows: Hit::serial */
static inline s64 boss_nextSerial() { return D_006A2F28++; }

/* A hit and the place where it works. */
struct boss_HitRequest {
    Hit hit;
    u128 from;              /* 0x50 */
    u128 to;                /* 0x60: only for HIT_CAPSULE and HIT_LINE */
    f32 radius;             /* 0x70 */
    Entity *source;         /* 0x74: the boss or the weapon; it does not hit itself */
    s32 shape;              /* 0x78: boss_HitShape */

    boss_HitRequest()
    {
        hit.power = 0.0f;
        (u128 &)hit.direction = 0;
        (u128 &)hit.position = 0;
        hit.kind = 0;
        hit.serial = boss_nextSerial();
    }
    boss_HitRequest(Hit h, u128 from_, u128 to_, f32 radius_, Entity *source_, s32 shape_)
    {
        hit = h;
        from = from_;
        to = to_;
        radius = radius_;
        source = source_;
        shape = shape_;
    }
};

/* The hits that a boss or a weapon deals in this frame. doUpdate adds them, interact calls boss_HitList_deliver. */
struct boss_HitList {
    s32 count;              /* no function checks that it stays below 8 */
    bool hit;               /* 0x04: boss_HitList_deliver hit the player */
    boss_HitRequest request[8]; /* 0x10 */

    boss_HitList();
};

/* A shape of a boss that others can hit. */
enum boss_ShapeKind {
    SHAPE_BOX = 0,
    SHAPE_SPHERE = 1,
    SHAPE_CAPSULE = 2
};

struct boss_Shape {
    s32 mask;               /* 0x00: which tests find it: 4 the hits of boss_HitRequest, 1 and 8 others */
    f32 radius;             /* 0x04 */
    Entity *owner;          /* 0x08 */
    s32 number;             /* 0x0C: the number that onHit and onTouch get */
    u128 position;          /* 0x10 */
    u128 direction;         /* 0x20: from one end of the capsule to the other */
    u128 size;              /* 0x30: of the box */
    WorldMatrix rotation;   /* 0x40: of the box */
    s32 kind;               /* 0x80: boss_ShapeKind */
};

/* The shapes of a boss in this frame. doUpdate adds them, doPreDraw calls boss_ShapeList_enter. */
struct boss_ShapeList {
    s32 count;
    boss_Shape shape[8];    /* 0x10 */
};

/* ---- The state of a boss --------------------------------------------------------------------------------------------- */

struct SpriteAnimation;     /* drawn on the screen; LayoutPlayer_construct constructs it */

/* The picture of a boss that slides over the screen before a strong attack (boss::Cutin). The game stops meanwhile. */
struct boss_Cutin : Entity {
    const void **eventVtable;   /* 0x58: the ModelEvent part */
    SpriteAnimation *animation; /* 0x5C */
    f32 delay;              /* 0x60: seconds until it begins */
    bool releasesPlayer;    /* 0x64: ends what the player does first */
    bool runs;              /* 0x65 */
    bool started;           /* 0x66 */

    boss_Cutin();           /* not defined: boss_Cutin_construct */
};

/* sizeof is 0x70. */

/* The energy of a boss. It is kept under a name while the stage runs, so that a second attempt can go on with it. */
struct boss_Energy {
    const void **vtable;
    f32 energy;             /* 0x04 */
    f32 before;             /* 0x08: at the end of the last frame */
    f32 full;               /* 0x0C */
    const char *name;       /* 0x10: tomoukiHP, ... */
    bool isKept;            /* 0x14 */
};

/* What a boss does when it is hit: the interface behind its own table. */
struct boss_HitListener {
    virtual void onHitEffect();         /* 0x00: every hit */
    virtual void onDamage(f32 power);   /* 0x04: every hit */
    virtual void onSmallFlinch();       /* 0x08: power from 5 to 14 */
    virtual void onFlinch();            /* 0x0C: power from 5 to 14 */
    virtual void onInterrupt();         /* 0x10: every hit while setFlinches is on, except within a series */
    virtual void onKnockDown();         /* 0x14: power from 14, or a series of hits with 10 together */
    virtual void onStrongHit();         /* 0x18: power from 5, or such a series */
};

/* Collects what the hits of one frame do to a boss. onHit calls boss_HitReaction_hit, doUpdate calls boss_HitReaction_report. */
struct boss_HitReaction {
    const void **vtable;
    /* what report tells the listener, in this order: damage, hitEffect, smallFlinch, interrupt, strongHit, flinch, knockDown */
    bool damage;            /* 0x04 */
    bool smallFlinch;       /* 0x05 */
    bool hitEffect;         /* 0x06 */
    bool interrupt;         /* 0x07 */
    bool strongHit;         /* 0x08 */
    bool flinch;            /* 0x09 */
    bool knockDown;         /* 0x0A */
    bool flinches;          /* 0x0B: off while an attack cannot be interrupted */
    bool addsUp;            /* 0x0C: hits close together count as one */
    f32 sum;                /* 0x10: power of the hits of this series */
    f32 power;              /* 0x14: of the last hit */
    f32 unknown_18;         /* set to 1 and to boss_flinchTime, never read here */
    f32 seriesTime;         /* 0x1C: seconds until the series ends */
};

struct FadePalette {
    s32 number;
    void *data;
};

/* Fades a texture through a list of palettes: parts of a boss that begin to glow. */
struct boss_PaletteFade {
    void *model;            /* 0x00: its scenery */
    /* 0x04: ClutBlender, which mixes two palettes */
    s32 unknown_04;
    FadePalette palette[2]; /* 0x08 */
    s32 current;            /* 0x18: which of the two is shown */
    s32 texture;            /* 0x1C: its number in the model */
    u8 pad20[4];
    f32 position;           /* 0x24: 0 is the first palette of the list, 1 the last one */
    f32 period;             /* 0x28: seconds from one end to the other */
    f32 time;               /* 0x2C */
    const char **palettes;  /* 0x30: their names */
    s32 count;              /* 0x34 */
    bool active;            /* 0x38 */
    s32 mode;               /* 0x3C: 0 takes the position as it was set, 1 moves it to and fro */
};

/* An effect that sticks to a point of a boss, and a sound. Both belong to the file "lists". */
struct boss_Effect {
    const void **vtable;    /* start, stop, ... */
    char point[0x20];       /* 0x04: name of the point of the model */
    WorldMatrix *matrix;    /* 0x24: relative to the point, or 0 */
    f32 delay;              /* 0x28: seconds until it starts */
    Entity *owner;          /* 0x2C */
    u8 pad30[0x38 - 0x30];
    bool usesMatrix;        /* 0x38 (probably) */
    bool endsWithObject;    /* 0x39: the destructor of this object ends the effect too */
    u8 pad3A[0x40 - 0x3A];
    simd::Octaword name;    /* 0x40: of the effect: fx_... */
    u8 pad60[0xE0 - 0x60];
};

struct boss_Sound {
    const void **vtable;    /* start, stop, ... */
    u8 pad04[0x79 - 0x04];
    bool unknown_79;
    u8 pad7A[0x80 - 0x7A];
};

/* The colors of the lamp on the helmet of a monkey boss, in the order in which they come. */
enum boss_LampColor {
    LAMP_BLUE = 0,
    LAMP_YELLOW = 1,        /* below 66 % of the energy */
    LAMP_RED = 2            /* below 33 % */
};

/* The lamp on the helmet of a monkey boss: its color shows how much energy is left. */
struct boss_Lamp {
    s32 color;              /* 0x00: boss_LampColor */
    s32 unknown_04;
    PuppetModel *model;     /* 0x08: with the texture "pipo" */
    bool removed;           /* 0x0C */
    boss_Effect red;        /* 0x10 */
    boss_Effect yellow;     /* 0xF0 */
    boss_Effect blue;       /* 0x1D0 */
};

/* The stars or birds over the head of a stunned boss (fx_ape_emotion_piyo). */
struct boss_DizzyStars {
    s32 unknown_00;
    bool shows;             /* 0x04 */
    f32 time;               /* 0x08: seconds since the effect was started */
    boss_Effect effect;     /* 0x10 */
};

/* Told by boss_PlayerEnergy_watch. */
struct boss_PlayerListener {
    virtual void onPlayerHurt();    /* 0x00 */
    virtual void onPlayerBeaten();  /* 0x04 */
};

/* Notices that the player lost energy: a boss laughs or cheers then. */
struct boss_PlayerEnergy {
    f32 energy;             /* in the last frame */
};

/* Music or speech that is read from the disc while it plays. */
struct boss_Stream {
    s32 number;             /* 0x00: 0 or 1, -1 for none */
    f32 time;               /* 0x04: seconds since boss_Stream_play */
};

/* An enemy that flies in a curve from the place where it was made to its target. */
struct EnemyJumpMoveEntity : Entity {
    s32 owner[2];           /* 0x58: handle of the enemy */
    simd::Vector velocity;  /* 0x60: units per second */
    boss_Throw curve;       /* 0x70 */
    simd::Vector place;     /* 0x90 */
    f32 time;               /* 0xA0: seconds left */

    EnemyJumpMoveEntity();  /* not defined: EnemyJumpMoveEntity_construct */
    virtual ~EnemyJumpMoveEntity() throw();
    virtual void update();
};

/* sizeof is 0xB0. */

/* The antenna of the boss that explodes after a fight (boss::Antenna). Its demo stops the game and ends the stage. */
struct boss_Antenna : boss_bossBase {
    boss_DemoEvent *event;  /* 0x124 */
    s32 burstLimit;         /* 0x128: frames until the next small explosion */
    s32 burstCount;         /* 0x12C */
    s32 soundLimit;         /* 0x130: frames until the next sound */
    s32 soundCount;         /* 0x134 */
    boss_Effect explosion[5];   /* 0x140: at mark_explo_a to e */
    boss_Effect smoke[12];      /* 0x5A0: at mark_smoke_a1 to c4 */
    boss_Effect burst[5];       /* 0x1020 */
    boss_Effect unused;         /* 0x1480: constructed, never started */
    boss_Sound sound[4];        /* 0x1560 */

    boss_Antenna();         /* not defined: boss_Antenna_construct */
    virtual ~boss_Antenna() throw();
    virtual void doUpdate();
    virtual const char *getStateName();
};

/* sizeof is 0x1760. */

extern "C" {

/* events */
void boss_DemoEvent_end(boss_DemoEvent *self);
void boss_DemoEvent_reset(boss_DemoEvent *self);
void boss_DemoEvent_setPlace(boss_DemoEvent *self, WorldMatrix place);
void boss_DemoEvent_keepPlayer(boss_DemoEvent *self);
void boss_beginFlagEvent(void);
void boss_endFlagEvent(void);

/* tables */
extern boss_DamageTable *boss_damageTable;
extern boss_ModeTable *boss_modeTable;
extern boss_FloatTable *boss_hpTable, *boss_distanceTable;
void boss_loadTables(void);
void boss_forgetTables(void);
WorldMatrix boss_getPointMatrix(void *model, const char *point);
s32 boss_getHero(void);
const char *boss_getHeroVehicle(void);
s32 boss_pickMode(s32 row);
s32 boss_pickModeByName(const char *row);
s32 boss_pickModeByNameOffset(const char *row, s32 offset);
Hit boss_makeHit(const char *attack, u128 direction, u128 position, s64 serial);
f32 boss_readFloat(const f32 *values, s32 index);
s32 boss_readInt(const s32 *values, s32 index);
void boss_readInts(s32 *out, const s32 *values, s32 count);
s32 boss_pickWeighted(const s32 *weights, s32 count);
s32 boss_findLevel(s32 value, const s32 *limits, s32 count);
s32 boss_findLevelFloat(const f32 *limits, s32 count, f32 value);
s32 boss_FloatTable_findLevel(boss_FloatTable *table, s32 row, f32 value);
f32 boss_FloatTable_lookUp(boss_FloatTable *table, s32 limits, s32 results, f32 value);
u128 boss_FloatTable_getVectorByName(boss_FloatTable *table, const char *row);
void boss_Throw_solve(boss_Throw *self, s32 unknown);

/* player and directions */
void boss_pushPlayerTo(u128 point);
void boss_placePlayerAt(u128 position, u8 release);
void boss_placePlayer(WorldMatrix place, u8 release);
f32 boss_getDistanceToPlayer(simd::Vector point);
simd::Vector boss_getPlayerDirection(void);
simd::Vector boss_getDirectionToPlayer(u128 from);
u128 boss_getDirection(u128 from, u128 to);
f32 boss_getFraction(f32 value, f32 low, f32 high);
s32 boss_getHpLevel(s32 row, s32 count, f32 share);
s32 boss_getDistanceLevel(simd::Vector a, simd::Vector b, s32 row);
f32 boss_getAngleBetween(u128 a, u128 b);
f32 boss_getCosine(simd::Vector a, simd::Vector b);
u128 boss_getViewDirection(void);
u128 boss_getCameraPosition(void);
f32 boss_getAngle(f32 x, f32 z);

/* motions */
void boss_Motion_construct(boss_Motion *self, const char *name);
void boss_Motion_constructEmpty(boss_Motion *self);
void boss_Motion_set(boss_Motion *self, const char *name);
f32 boss_Motion_advance(boss_Motion *self);
u128 boss_Motion_getPosition(boss_Motion *self, s32 track);
WorldMatrix boss_Motion_getRotation(boss_Motion *self, s32 track);
u128 boss_Motion_getScale(boss_Motion *self, s32 track);
WorldMatrix boss_Motion_getMatrix(boss_Motion *self, s32 track);
s32 boss_Motion_findTrack(boss_Motion *self, const char *track);
void boss_Motion_sample(boss_Motion *self, s32 track, boss_MotionKey *out);
void boss_Util_MotionCamera_constructOne(boss_Util_MotionCamera *self, const char *motion, const char *track);
void boss_Util_MotionCamera_construct(boss_Util_MotionCamera *self, const char **motions, s32 count, const char *track);
void boss_Util_MotionCamera_remove(boss_Util_MotionCamera *self);

/* genie, player, camera */
struct Genie *boss_getGenie(void);
f32 boss_getGenieTime(void);
u128 boss_getPlayerPosition(void);
void boss_switchCamera(const char *name, f32 seconds);
bool boss_isPlayerAlive(void);
void boss_holdPlayer(void);
void boss_releasePlayer(void);
s32 boss_isSkipPressed(void);

/* hits */
void boss_HitList_add(boss_HitList *self, const boss_HitRequest *request);
void boss_HitList_addPoint(boss_HitList *self, u128 point, Entity *source, Hit hit);
void boss_HitList_addSphere(boss_HitList *self, u128 point, Entity *source, Hit hit, f32 radius);
void boss_HitList_addCapsule(boss_HitList *self, u128 from, u128 to, Entity *source, f32 radius, Hit hit);
void boss_HitList_addLine(boss_HitList *self, u128 from, u128 to, Entity *source, Hit hit);
void boss_HitList_deliver(boss_HitList *self);
void boss_HitList_clear(boss_HitList *self);
s32 boss_HitRequest_deliver(boss_HitRequest *self);
void boss_HitRequest_drawDebug(boss_HitRequest *self);
WorldMatrix boss_getBoneMatrix(void *puppet, s32 bone);
void boss_ShapeList_enter(boss_ShapeList *self);
void boss_Shape_setBox(boss_Shape *self, s32 mask, u128 position, const WorldMatrix *rotation, u128 size, Entity *owner, s32 number);
void boss_Shape_setSphere(boss_Shape *self, s32 mask, u128 position, Entity *owner, s32 number, f32 radius);
void boss_Shape_setCapsule(boss_Shape *self, s32 mask, u128 position, u128 direction, Entity *owner, s32 number, f32 radius);
void boss_Shape_enter(boss_Shape *self);
void boss_Shape_drawDebug(boss_Shape *self);

/* the state of a boss */
s32 boss_Cutin_create(const char *picture, u8 releasesPlayer, f32 delay);
void boss_Cutin_construct(boss_Cutin *self, const char *picture, u8 releasesPlayer, f32 delay);
void boss_Energy_save(boss_Energy *self);
void boss_HitReaction_reset(boss_HitReaction *self);
void boss_HitReaction_clearReports(boss_HitReaction *self);
void boss_Lamp_show(boss_Lamp *self, u8 on);
void boss_Stream_stop(boss_Stream *self);
void boss_Antenna_construct(boss_Antenna *self);

}

#endif
