#ifndef GAME_ENEMIES_GENERATOR_H
#define GAME_ENEMIES_GENERATOR_H

/*
 * What the producers of enemies share: the enemies zak_gen_nrm and zak_gen_sky, which throw others, and the state
 * "enemyspawn" of the points where enemies appear.
 *
 * EnemyGenerator decides when the next enemy comes and how many come one after the other. ThrownEnemy is an enemy on its way
 * from the producer to the ground: only a model, mostly the head of a zak_gnd_nrm. The real enemy is created where it lands.
 *
 * The manager of enemies (manager.h) does not use these classes; it only shares the table genprof.exdb.
 */

#include "game/entity.h"
#include "game/enemies/navigation_bodies.h"
#include "game/enemies/navigation_walkers.h"
#include "game/enemies/settings.h"

struct EnemyGenerator;
struct Scene;
struct Model;

/* The producer, or a part of it, that makes the enemies when the generator says so. */
struct EnemyGeneratorListener {
    /* Makes one enemy. first, last: whether it is the first or the last one of its group; both for a single one. The enemies
     * zak_gen choose their motion with them (t0jf_ONE, t0jf_FIRST, t0jb_GEN, t0jf_LAST) and throw the enemy in the middle of
     * it, so it can come some time after this call. */
    virtual void onGenerate(EnemyGenerator *generator, const simd::Octaword *enemyType, u8 first, bool last);
};

enum EnemyGeneratorMode {
    GENERATOR_ON_REQUEST = 0,   /* groups come only when somebody asks for them */
    GENERATOR_AUTOMATIC = 1     /* one group after the other, since EnemyGenerator_boot */
};

/*
 * The plan of a producer. The enemies come in groups of 1 to 10; a lottery decides how many. Its numbers stand in a row of
 * genprof.exdb:
 *   generation_enemy        the type of the enemies
 *   generation_cycle        seconds from one enemy of a group to the next
 *   lottery_cycle           seconds from the last enemy of a group to the next lottery
 *   generation_probability  percent: whether the lottery gives a group at all
 *   plural_probability1-10  the weight of each size of a group
 *   enemy_max               a group of the lottery is not larger than what is missing to so many living enemies
 *
 * The producer sets the listener, counts livingCount up and down itself, and clears waiting when the first enemy is out.
 */
struct EnemyGenerator {
    GeneratorProfile *profile;          /* 0x00: 0: it does nothing */
    EnemyGeneratorListener *listener;   /* 0x04 */
    s32 mode;                           /* 0x08: EnemyGeneratorMode */
    s32 livingCount;                    /* 0x0C: how many of its enemies live */
    s32 remaining;                      /* 0x10: how many enemies of the present group are still to come */
    s32 timer;                          /* 0x14: frames until the next enemy or the next lottery; negative: stopped */
    b8 stopsAfterGroup;                 /* 0x18: no lottery follows a group. A request sets it, and it stays set */
    u8 waiting;                         /* 0x19: the first enemy of a group has been announced, but is not out yet; with
                                         * GENERATOR_ON_REQUEST the timer stands still meanwhile */
    s32 weights[16];                    /* 0x1C: for groups of 1, 2, ... enemies; only ten of them are used */
};

/* sizeof is 0x5C. */

/* A running effect: its place in the list of effects and the number of its user. -1, -1: none. */
struct EffectReference {
    s16 index, serial;
};

struct ThrownEnemy;

struct ThrownEnemyListener {
    /* The thrown enemy has landed. The producers create the real enemy there and delete the thrown one. */
    virtual void onLanded(ThrownEnemy *thrown);
};

/*
 * An enemy that has been thrown and is still in the air. It is a soft ball (navigation_bodies.h) that flies, bounces and
 * rolls, with a model on it. It lands when it lies still, or, with landingHeight, as soon as the ground is near.
 */
struct ThrownEnemy {
    SoftBall ball;                      /* 0x010 */
    simd::Octaword enemyType;           /* 0x1E0: the type of the enemy that it becomes */
    Scene *scene;                       /* 0x200: contains the model */
    Model *model;                       /* 0x204 */
    NavWalker walker;                   /* 0x210: keeps it above the triangles on which enemies walk */
    ThrownEnemyListener *listener;      /* 0x360 */
    f32 radius;                         /* 0x364: of the ball and its shadow; also the least distance from a border */
    f32 enemyScale;                     /* 0x368: the size of the enemy, probably; nobody reads it */
    f32 landingHeight;                  /* 0x36C: landing_range of the profile; 0: it has to come to rest on the ground */
    b8 aboveMesh;                       /* 0x370: it has reached the triangles and does not leave them any more */
    b8 lost;                            /* 0x371: it touched nothing for a second; nobody reads it */
    s32 airFrames;                      /* 0x374: how long it has touched nothing */
    s32 contacts;                       /* 0x378: which points of the ball touched something last, one bit for each */
    s32 restFrames;                     /* 0x37C: how long contacts has not changed */
    b8 resting;                         /* 0x380 */
    Entity *producer;                   /* 0x384: the ball does not collide with it */
    EffectReference trail;              /* 0x388: the effect fx_zak_ComBirth1_m that follows it */

    virtual ~ThrownEnemy() throw();
};

/* sizeof is 0x390. */

extern "C" {
/* The row of genprof.exdb with this name. */
GeneratorProfile *generatorProfile_find(const simd::Octaword *name);

void EnemyGenerator_setProfile(EnemyGenerator *self, const simd::Octaword *profileName);
void EnemyGenerator_request(EnemyGenerator *self, s32 count);
void EnemyGenerator_boot(EnemyGenerator *self);
void EnemyGenerator_update(EnemyGenerator *self);
void EnemyGenerator_cancel(EnemyGenerator *self);
s32 EnemyGenerator_countFree(EnemyGenerator *self);

/* speed: the horizontal part of the velocity. */
u128 enemyGenerator_getThrowVelocity(const simd::Vector *from, const simd::Vector *to, f32 speed);

/*
 * Throws an enemy of the type enemyType that looks like the model modelName until it has landed. position: where it
 * starts. velocity: units per second; enemyGenerator_getThrowVelocity gives the right one for a target. Both producers take
 * a radius of 2.
 */
void ThrownEnemy_construct(ThrownEnemy *self, Scene *scene, const simd::Vector &position, const simd::Vector &velocity,
                           const simd::Octaword &enemyType, const simd::Octaword &modelName, Entity *producer, f32 radius,
                           f32 enemyScale);

u128 ThrownEnemy_getPosition(ThrownEnemy *self);
u128 ThrownEnemy_getDirection(ThrownEnemy *self);
u8 ThrownEnemy_replaceTexture(ThrownEnemy *self, const simd::Octaword *texture, const simd::Octaword *replacement);
void ThrownEnemy_preDraw(ThrownEnemy *self);
void ThrownEnemy_draw(ThrownEnemy *self);
void ThrownEnemy_update(ThrownEnemy *self);
}

#endif
