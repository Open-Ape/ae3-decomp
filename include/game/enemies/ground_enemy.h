#ifndef GAME_ENEMIES_GROUND_ENEMY_H
#define GAME_ENEMIES_GROUND_ENEMY_H

/*
 * EnemyEntity_default: an enemy on foot as an object of the game world. EnemyEntity_create makes one for every type that it does not know by name
 * (zak_gnd_nrm and the others that only differ in their settings), and enemy_createOnFoot one of the type zak_gnd_nrm.
 *
 * Its life:
 *
 *   constructor         reads the row of the type in enemyprof.exdb and loads the motions and colors. There is no model yet
 *   part "enemy"        whoever made the enemy (a stage script, a producer, a boss) sets options, then calls start once: the model appears, the
 *                       enemy looks for its place on the mesh of the stage, and its state machine begins
 *   each frame          interact, update, preDraw go on to the process (GroundBehavior), which does what the present state says
 *   remove              hides the model, tells the producer, and ends the object if asked to
 *
 * What the enemy is made of is in GroundEnemy (gnd_enemy.h), its member `self`; what it does is in GroundBehavior.h, its states are in gnd_states.h.
 */
#include "game/enemies/puppet.h"
#include "game/enemies/enemy_entity.h"
#include "game/enemies/gnd_enemy.h"
#include "game/enemies/gnd_states.h"
#include "game/enemies/navigation_walkers.h"

struct EnemyEntity_default;

/*
 * The part "enemy". The options, all with a text as value:
 *
 *   appearance_type   "none", "animseq" (plays a motion), "jump" (jumps in from its place to the landing point)
 *   leave_type        "none", "animseq"
 *   walk_velocity, jump_stride, enter_stride, ambush_type       in place of the column of enemyprof.exdb with this name
 *   TARGET            a point of the stage: where it lands
 *   AMBUSH_NAV        triangles of the mesh; the enemy wakes up when the player is on one of them
 *   FIT_HEIGHT        how high above the ground it is at first, for those that fly; later it goes to the height at which it was created
 *   MONKEY            the name of the monkey that hangs below it
 *   ROOT_TAG          marches from point to point; the names of the points begin with this text
 *   LEADER            the name of the enemy that it follows
 *   MODEL             another model
 */
struct GroundEnemyPart : EnemyInterface {
    EnemyEntity_default *owner;

    GroundEnemyPart(EnemyEntity_default *enemy) { begin(owner, enemy); }
    /* matching device: the member by reference, or its address is worked out from the part and not from the object. */
    static void begin(EnemyEntity_default *&owner, EnemyEntity_default *enemy) { owner = enemy; }

    virtual s32 getReturnCode();
    virtual const simd::Octaword *getType();
    virtual void setOptions(s32 count, const EnemyOption *options);
    virtual void setGenerator(void *generator);
    virtual void setListener(void *listener);
    virtual void *getListener();
    virtual void attack(s32 kind);
    virtual void start();
    virtual void remove(bool kill);
    virtual void hold(bool held);
    virtual bool isHeld();
    virtual Puppet *getPuppet();
    virtual const simd::Octaword *getPlace();
    virtual void encounter();
    virtual void *getMembers(s32 *count);       /* the points of its march (StagePoint **), not enemies */
    virtual s32 getMemberCount();               /* GroundEnemy::unknown_150: probably how far the march is */
    virtual bool skipAppearance();              /* looks for its place on the mesh; always true */

    EnemyProfile *changeProfile();
};

/* "monkey_hanger": a rope below a flying enemy, on which a monkey hangs. */
struct MonkeyHangerInterface {
    virtual void attach(Entity *monkey) = 0;    /* 0x00: the rope appears */
    virtual void detach() = 0;                  /* 0x04: the rope is hidden */
    virtual void getPlace(EnemyMatrix *out) = 0; /* 0x08: where the monkey is to hang */
};

struct GroundHangerPart : MonkeyHangerInterface {
    EnemyEntity_default *owner;

    GroundHangerPart(EnemyEntity_default *enemy) : owner(enemy) {}

    virtual void attach(Entity *monkey);
    virtual void detach();
    virtual void getPlace(EnemyMatrix *out);
};

struct EnemyEntity_default : EnemyEntity {
    GroundEnemyPart enemyPart;          /* 0x68: "enemy" */
    GroundHangerPart hangerPart;        /* 0x70: "monkey_hanger" */
    u8 pad78[0x80 - 0x78];
    EnemyType type;                     /* 0x80 */
    simd::Octaword model;               /* 0xA0: from the column model_exdb or the option MODEL */
    simd::Vector direction;             /* 0xC0: where it looks at first */
    enemy::GroundEnemy self;            /* 0xD0 */
    bool ownsProfile;                   /* 0x9A0: self.profile is a copy that options have changed */
    bool ownsAmbush;                    /* 0x9A1: AMBUSH_NAV was there; only the first one counts */
    NavWalker walker __attribute__((aligned(16)));  /* 0x9B0: keeps it on the mesh */
    bool fresh;                         /* 0xB00: nothing has been called yet */
    enemy::zak_gnd::LogTracer log;      /* 0xB04 */

    EnemyEntity_default(const simd::Octaword &name, const char *type, simd::Vector position, simd::Vector direction, simd::Vector scale) throw();
    virtual ~EnemyEntity_default() throw();
    virtual void *doQuery(u128 part);
    virtual bool doGetMatrix(u128 point, Matrix *out);
    virtual void doOnTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 doOnHit(Entity *source, s32 shape, const Hit *hit);
    virtual void doPreDraw();
    virtual void doInteract();
    virtual void doUpdate();
    virtual void doOnKill();
};                                      /* 0xB10 */

#endif
