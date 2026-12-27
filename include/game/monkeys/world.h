#ifndef GAME_MONKEYS_WORLD_H
#define GAME_MONKEYS_WORLD_H

#include "game/monkeys/monkey.h"
#include "game/monkeys/processes.h"
#include "game/monkeys/vector.h"

/*
 * What the sources of the monkeys use from other areas of the game. Functions that still have the name of their address are
 * explained here.
 */
extern "C" {
int snprintf(char *text, u32 size, const char *format, ...);
void *_Znwj(u32 size);
void _ZdlPv(void *memory);
simd::Octaword Octaword_fromText(const char *text) throw();
/* Plays a sound at a place. The numbers are the same nearly everywhere: volume 64, 64, no delay, pitch 1. */
s32 sound_playAt(const simd::Octaword *sound, u128 position, s32 a, s32 b, s32 c, s32 d, s32 e, f32 pitch);

Entity *getPlayer();
s32 player_isAlive();               /* profile.cpp */
void Entity_kill(Entity *self);

/* A pointer to an object that stays right when the object is deleted. */
struct EntityHandle {
    Entity *entity;
};
void EntityHandle_destruct(EntityHandle *self);
Entity *EntityHandle_assign(EntityHandle *self, Entity *entity);
bool EntityHandle_isValid(const EntityHandle *self);

/* What the kinds of hits do to an object, from a table of the game; DamageReceiver_getReaction finds the line for a hit. */
struct HitEffect {
    u128 effect;                /* "ignore": nothing */
};
void *findDamageReceiver(const simd::Octaword &table);
const HitEffect *DamageReceiver_getReaction(void *table, const Hit *hit);

/* A set of EntityKind; the constructor takes up to four, 0 for none. */
struct EntityKinds;
void EntityKinds_constructFromFour(EntityKinds *self, s32 first, s32 second, s32 third, s32 fourth);
struct EntityKinds {
    u32 bits;
    EntityKinds(s32 a, s32 b, s32 c, s32 d) { EntityKinds_constructFromFour(this, a, b, c, d); }
    bool has(s32 kind) const { return bits & (1 << kind); }
};

bool entities_isKindStopped(s32 kind);

/* The shots. An empty name stands for none; kind is a row of the table of these shots. */
void Missile_create(const simd::Octaword *name, const simd::Octaword *kind, u128 position, u128 direction,
                          Entity *target, Entity *owner);
void BananaTrap_create(const simd::Octaword *name, const simd::Octaword *kind, simd::Vector position,
                             simd::Vector direction, Entity *owner);
void *Paralyzer_create(const simd::Octaword *name, const simd::Octaword *kind, u128 position, u128 direction,
                             Entity *owner);
void *Bullet_create(const simd::Octaword *name, const simd::Octaword *kind, u128 position, u128 direction,
                                   Entity *owner);
void Grenade_create(const simd::Octaword *name, const simd::Octaword *kind, u128 position, u128 target);
void ThrownStone_create(const simd::Octaword *name, const simd::Octaword *kind, u128 position, u128 target,
                                 Entity *owner);
void GeneratorEntitySettings_construct(void *generatorSettings);            /* their constructor */
void GeneratorEntity_create(void *generatorSettings);

/* The marks above the head in the stages of Mesal Gear: ! and ?. */
void attentionMark_showExclamation(const Matrix *place, const simd::Octaword *monkey);
void attentionMark_showQuestion(const Matrix *place, const simd::Octaword *monkey);

/* The stage is one of Mesal Gear Solid ("mgs..."). */
bool stage_isSnakeGame();
}

extern f32 game_pictureTime;          /* the seconds since the last frame, 1/60 */
extern void *navGraphs[];      /* the surfaces on which monkeys can walk, by number */

extern bool preference_monkey_debug, preference_hideAll;     /* the debug display is on; it is off for the moment */

/* A curve through three points. */
struct Curve;
extern "C" void Curve_setThreePoints(Curve *self, u128 start, u128 middle, u128 end, s32 closed);
struct Curve {
    Matrix basis[2];
    u128 point, tangent;
    void *coefficients;
    f32 t;
    s32 flags, closed;

    Curve(u128 start, u128 middle, u128 end)
    {
        Matrix_construct(&basis[0]);
        Matrix_construct(&basis[1]);
        Curve_setThreePoints(this, start, middle, end, 0);
    }
};

/* A set of four numbers as a vector. */
static inline u128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

namespace monkey {

/* A motion that plays on a model, with the moments that are marked in it ("TRIGGER"). */
struct MotionPlayer {
    Model *model;               /* 0x00: 0 while nothing plays */
    f32 marks[8];               /* 0x04 */
    f32 rate;                   /* 0x24: seconds of the game for one second of the motion */
};

struct PathSequences;

/* Watches a trigger: an object of the stage, found by its name, that is on or off (motion_events.cpp). */
struct TriggerState;
struct TriggerWatch {
    TriggerState *state;

    TriggerWatch();
    ~TriggerWatch();
};

/* Plays a path sequence: the model goes along a fixed way and plays the motions that the file monkey_pathseq has for it
 * (path_sequence.cpp). */
struct SequenceState;
struct SequencePlayer {
    SequenceState *state;       /* 0 while nothing plays */

    SequencePlayer() : state(0) {}
    ~SequencePlayer();
};

/* The moments of a motion that are marked with TRIGGER, in seconds. */
struct MotionMarks {
    f32 times[8];
    s32 count;
};

extern "C" {
/* The model. Angles are in radians, 0 is towards +z. */
void Puppet_setPosition(Model *model, const simd::Vector *position);     /* moves it to a place */
void Puppet_setDirection(Model *model, simd::Vector direction);           /* turns it at once */
void Puppet_setAngle(Model *model, f32 angle);                        /* the same with an angle */
f32 Puppet_getAngle(const Model *model);                              /* its angle */
void Puppet_setContext(Model *model, s32 which);
void Puppet_setFog(Model *model, u128 colour, f32 amount);          /* mixes a colour into it */
void Puppet_clearContext(Model *model);                                   /* ends what Puppet_setContext began */
bool Puppet_isOnScreen(const Model *model, bool drawn);                 /* it is near enough to be animated */
void Puppet_attachModel(Model *model, const simd::Octaword &part);       /* shows a part of the model */
void Puppet_detachModel(Model *model, const simd::Octaword *part);       /* hides it */
Matrix Puppet_markMatrixByName(const Model *model, const simd::Octaword &point);  /* the matrix of one of its points */
void Puppet_getMarkMatrixByName(const Model *model, const simd::Octaword *point, Matrix *out);   /* the same into a matrix of the caller */
/* Lets the model play a motion, if it does not play it already; not 0 if it has to begin. The second function begins it. */
s32 Puppet_setMotion(Model *model, const simd::Octaword *motion, s32 loops, s32 slot, f32 start);
void Puppet_applyMotions(Model *model);
f32 Puppet_getMotionLength(Model *model, s32 slot, s32 unused);              /* how many seconds the motion takes at rate 1 */
void Puppet_setRate(Model *model, s32 slot, f32 rate);               /* its speed */
/* Begins a motion: rate 1 as it was made. */
MotionPlayer MonkeyMotion_construct(Model *model, const simd::Octaword &motion, f32 rate);
bool MonkeyMotion_isOver(const MotionPlayer *player);                     /* it has ended */
f32 MonkeyMotion_getTime(const MotionPlayer *player);                      /* seconds since it began */
f32 MonkeyMotion_getLength(const MotionPlayer *player);                      /* how many seconds it takes */
f32 angleOfDirection(simd::Vector direction);                          /* the angle of a direction */

/* model.cpp: an effect at the lamp of the monkey; the second one with a sound as well. */
void monkeyBody_showEmotion(Body *body, const simd::Octaword &effect);
void monkeyBody_showEmotionWithSound(Body *body, const simd::Octaword &effect, const simd::Octaword &sound);

/* attack.cpp: the columns event_type and action_config of an event. */
const simd::Octaword *monkeyEvent_getType(const Event *self);
const simd::Octaword *monkeyEvent_getConfig(const Event *self);
void monkeyEvent_restart(Event *self, u8 again);     /* it is over: a new time until the next one */

/* motion_events.cpp */
void MotionTriggers_construct(MotionMarks *self, const simd::Octaword *motion);        /* reads the marks of a motion */
/* How to turn arm and neck of a model so that it aims at a target. weight goes from 0 (not at all) to 1. */
struct AimPose {
    Matrix arm, neck;
    u128 direction;             /* from the hand to the target */
};
AimPose MonkeyAimPose_construct(Model *model, u128 target, u128 facing, f32 weight);

/* model.cpp: turns a joint of the monkey for one frame, in addition to its motion. */
void monkeyBody_turnJoint(Body *body, const simd::Octaword &joint, const Matrix *turn);

/* senses.cpp: more about each of them in senses.h */
s32 senses_getAlarm(const Senses *self);            /* it has noticed the player */
bool senses_isSuspicious(const Senses *self);
void senses_suspect(Senses *self, u128 place);      /* it goes to look there */
bool senses_seesDance(const Senses *self);
bool senses_seesFriend(const Senses *self);
Entity *senses_getEnemy(const Senses *self);        /* whom it has noticed */
u128 senses_getTarget(const Senses *self);          /* where the player is, as far as the monkey knows */
Entity *senses_getGirl(const Senses *self);         /* the player whom it has fallen for, 0 for none */
f32 senses_getSightDistance(const Senses *self);
f32 senses_getSightAngle(const Senses *self);

const simd::Octaword *Puppet_getMotionName(const Model *model, s32 slot);  /* the name of the motion that plays */

simd::Vector randomDirectionInSpace();                       /* a random direction of length 1 */
s128 simd_withW(s128 v, f32 w);                  /* v with another fourth number */
Matrix *Matrix_fromQuaternion(Matrix *out, simd::Vector quaternion);    /* the turn that a quaternion describes */

/* The mesh on which monkeys walk: triangles, each with its three points and the three triangles beside it. */
struct Route;
u16 **NavGraph_findTriangle(void *mesh, u128 place);            /* the triangle under a place */
u128 NavTriangle_getCorner(u16 **triangle, s32 corner);         /* one of its corners */
s32 NavTriangle_getLinkKind(u16 **triangle, s32 side);                    /* what kind of neighbour is there: 2 is behind a gap */
s32 NavTriangle_contains(u16 **triangle, u128 place, f32 tolerance);   /* the place lies in it */
simd::Vector NavTriangle_clip(u16 **triangle, simd::Vector from, simd::Vector to); /* where the line leaves it */
void NavTriangle_draw(u16 **triangle, s128 colour, s32 mode);      /* for the debug display */
s32 AreaPath_getExit(Route *route, s32 step);                      /* the side through which the route leaves a triangle */

/* The mesh of the walls: the last point on the way from one place to another that can be reached. */
simd::Vector navTriangle_followLine(u16 **triangle, simd::Vector from, simd::Vector to, u16 ***last);
/* motion_events.cpp: the ground below a place, by the triangle and by the walls and floors; what it stands on. */
struct Ground {
    simd::Vector point;
    void *object;
};
simd::Vector MonkeyGround_findOnTriangle(Ground *out, simd::Vector place, u16 **triangle);
u128 MonkeyGround_findFarBelow(Ground *out, u128 place);        /* the ground or the water below a place, for a fall */
void MonkeyGround_construct(Ground *out, u128 place);        /* the ground near a place */
f32 MonkeyMotion_getTriggerTime(const MotionPlayer *player, s32 number);  /* when a mark of the motion comes, in seconds */
/* Moves the model as far as the head of the monkey has moved in its motion, unless something is in the way. */
void monkeyPuppet_keepHeadOffWall(void *step, Model *model);
/* steal_gadget.cpp: a flash and a sound: the monkey has lost its gadget. */
void MonkeyGadget_showDrop(Gadget *gadget);
void matrix_fromPositionAndDirection(u128 position, u128 direction, Matrix *out);     /* profile.cpp: a matrix from both */

/* motion_events.cpp */
void TriggerWatch_construct(TriggerWatch *self);
void TriggerWatch_destruct(TriggerWatch *self);
void TriggerWatch_setName(TriggerWatch *self, const simd::Octaword &name);
bool TriggerWatch_isOn(TriggerWatch *self);
void trigger_set(const simd::Octaword &name);           /* switches the trigger with this name on */

/* path_sequence.cpp */
/* A process that plays the path sequence with this name. */
Process *monkeyProcess_createSequence(Body *body, const simd::Octaword &name);
extern PathSequences *D_00696C80;   /* those of the present stage */
PathSequence *ActionSequences_find(PathSequences *self, const simd::Octaword &name);
void PathSequencePlayer_start(SequencePlayer *self, Model *model, const simd::Octaword &name);
s32 PathSequencePlayer_update(SequencePlayer *self);    /* one frame; 0 when the sequence is over */
void PathSequencePlayer_destruct(SequencePlayer *self);

/* carry_gadget.cpp, more in carry_gadget.h: the net or the club that the player has lost lies on the ground, and one of its two points. */
s32 droppedGadget_exists();
simd::Vector droppedGadget_getCurrentPlace();
/* carry_gadget.cpp: whether the monkey with this number is still free; in the stages of Mesal Gear always */
bool monkey_isFree(s32 index);
}

inline TriggerWatch::TriggerWatch() { TriggerWatch_construct(this); }
inline TriggerWatch::~TriggerWatch() { TriggerWatch_destruct(this); }
inline SequencePlayer::~SequencePlayer() { PathSequencePlayer_destruct(this); }

}

#endif
