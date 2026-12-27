#ifndef GAME_ENEMIES_ENEMY_ENTITY_H
#define GAME_ENEMIES_ENEMY_ENTITY_H

/*
 * The enemies as objects of the game world. EnemyEntity_create (create.cpp) makes one from the name of its type:
 *
 *   type "zak_btk_nrm"  ->  EnemyEntity_zak_btk_nrm { ..., machine, process (Butanko), log, ... }
 *
 * The entity itself does nearly nothing. It holds the state machine of the enemy, the process with all its data and the tracer, and it hands each call of
 * the world (interact, update, preDraw, a hit, a touch) on to the process.
 *
 * There are two kinds. The enemies below EnemyEntity stand in the list of all enemies (EnemyList), so that others find them with nextEnemy: they
 * override doInteract, doUpdate, ... in place of interact, update, ... The producers, the elephants, the cameras, the monkey robot and the flying
 * saucer are not in the list. The enemies on foot are EnemyEntity_default (ground_enemy.h).
 *
 * The processes are described here only as far as the entities need them; what they do is in their own headers.
 */
#include "game/entity.h"
#include "game/enemies/enemy_interface.h"
#include "game/enemies/manager.h"
#include "game/enemies/settings.h"
#include "game/enemies/state_machine.h"
#include "game/enemies/btk_states.h"
#include "game/enemies/dro_states.h"
#include "game/enemies/elephant_states.h"
#include "game/enemies/gen_states.h"
#include "game/enemies/kiz_cam_states.h"
#include "game/enemies/pow_states.h"
#include "game/enemies/shi_states.h"
#include "game/enemies/sky.h"
#include "game/enemies/srb_states.h"
#include "game/enemies/ufo_states.h"

struct EntityHandle;
struct Puppet;
struct PlayerPart;
struct StagePoint;

extern "C" {
Entity *EntityHandle_get(EntityHandle *self);          /* the object, 0 if it is gone */
Entity *getPlayer();
void enemyPoints_releaseAreaTriangles(s32 *points) throw();      /* gives back what the option AMBUSH_NAV looked up */
extern const u128 enemy_NAME_player;                      /* "player" */
}

namespace enemy {



/* The process of zak_gen_nrm, which lets other enemies come out of its body. */
struct GroundGenerator : zak_gen::Process {
    u8 pad04[0x8 - 0x4];
    void *listener;                         /* 0x08: set from outside; is told when enemies come out */
    s32 logDepth;                           /* 0x0C: how many events are being handled, for the log */
    u8 pad10[0x14 - 0x10];
    Puppet *puppet;                         /* 0x14: its model */
    u8 pad18[0x500 - 0x18];
    u32 player[2];                          /* 0x500: EntityHandle: the player */
    u8 pad508[0x860 - 0x508];
    u32 generator[3];                       /* 0x860: EnemyGenerator: decides when the next enemies come (generator.h) */
    s32 livingCount;                        /* 0x86C: a field of it: how many of its enemies live */
    u8 pad870[0x8CC - 0x870];
    StagePoint *target;                     /* 0x8CC: from the option GEN_TARGET: where the enemies jump to */
    u8 pad8D0[0x920 - 0x8D0];

    GroundGenerator(zak_gen::Machine *machine) throw();
    virtual ~GroundGenerator() throw();
    void initialize(Entity *entity, const simd::Octaword &name, const simd::Octaword &type, const simd::Vector &position,
                    const simd::Vector &direction, const simd::Vector &scale) throw();
    s32 onHit(zak_gen::Machine *machine, Entity *source, s32 shape, const Hit *hit) throw();
    void onTouch(zak_gen::Machine *machine, Entity *other, s32 otherShape, s32 shape, const u128 &point) throw();
    void setProfile(const simd::Octaword &name) throw();     /* a row of genprof.exdb */
};

/* The process of zak_gen_sky, which flies and drops other enemies. */
struct SkyGenerator : zak_gen::Process {
    u8 pad04[0x8 - 0x4];
    void *listener;                         /* 0x08: set from outside; is told when enemies come out */
    s32 logDepth;                           /* 0x0C: how many events are being handled, for the log */
    u8 pad10[0x14 - 0x10];
    Puppet *puppet;                         /* 0x14: its model */
    u8 pad18[0x4B0 - 0x18];
    u32 player[2];                          /* 0x4B0: EntityHandle: the player */
    u8 pad4B8[0x7B8 - 0x4B8];
    u32 generator[3];                       /* 0x7B8: EnemyGenerator: decides when the next enemies come (generator.h) */
    s32 livingCount;                        /* 0x7C4: a field of it: how many of its enemies live */
    u8 pad7C8[0x824 - 0x7C8];
    StagePoint *target;                     /* 0x824: from the option GEN_TARGET: where the enemies jump to */
    u8 pad828[0xA18 - 0x828];
    s32 *ambushPoints;                      /* 0xA18: from the option AMBUSH_NAV */
    s32 ambushPointCount;                   /* 0xA1C: how many */
    u8 padA20[0x3020 - 0xA20];

    SkyGenerator(zak_gen::Machine *machine) throw();
    virtual ~SkyGenerator() throw();
    void initialize(Entity *entity, const simd::Octaword &name, const simd::Octaword &type, const simd::Vector &position,
                    const simd::Vector &direction, const simd::Vector &scale) throw();
    s32 onHit(zak_gen::Machine *machine, Entity *source, s32 shape, const Hit *hit) throw();
    void onTouch(zak_gen::Machine *machine, Entity *other, s32 otherShape, s32 shape, const u128 &point) throw();
    void setProfile(const simd::Octaword &name) throw();     /* a row of genprof.exdb */
    void setMembers(const u128 *tag) throw();   /* makes room for as many objects as begin with the tag */
    void releasePoints()
    {
        s32 *&points = ambushPoints;    /* matching device: by reference, see Trigger */
        if (points)
            enemyPoints_releaseAreaTriangles(points);
    }
};

/* The process of the elephants zak_zou_nrm and zak_zou_man. */
struct Elephant : zak_zou::Process {
    u8 pad04[0x8 - 0x4];
    s32 logDepth;                           /* 0x08: how many events are being handled, for the log */
    u8 pad0C[0x28 - 0xC];
    Puppet *puppet;                         /* 0x28: its model */
    u8 pad2C[0x670 - 0x2C];
    u32 player[2];                          /* 0x670: EntityHandle: the player */
    PlayerPart *playerPart;                 /* 0x678: what the player answers to query("player") */
    u8 pad67C[0x6DC - 0x67C];
    bool hasFreeSeat;                       /* 0x6DC: a monkey can get in */
    u8 pad6DD[0x6DE - 0x6DD];
    bool triggered;                         /* 0x6DE: what its part "Trigger" shows */
    u8 pad6DF[0xD98 - 0x6DF];
    u32 player2[2];                         /* 0xD98: EntityHandle: the player once more */
    u8 padDA0[0x35D0 - 0xDA0];

    Elephant(zak_zou::Machine *machine) throw();
    virtual ~Elephant() throw();
    void initialize(Entity *entity, const simd::Octaword &name, const simd::Octaword &type, const simd::Vector &position,
                    const simd::Vector &direction, const simd::Vector &scale) throw();
    s32 onHit(zak_zou::Machine *machine, Entity *source, s32 shape, const Hit *hit) throw();
    void onTouch(zak_zou::Machine *machine, Entity *other, s32 otherShape, s32 shape, const u128 &point) throw();
    bool getMatrix(zak_zou::Machine *machine, u128 point, Matrix *out) throw();
    void *query(u128 part) throw();
    void board(zak_zou::Machine *machine, const simd::Octaword *monkey, const simd::Octaword *model) throw();
};

/* The process of zak_pow_nrm, the walking machine that a monkey drives. */
struct PowerLoader : zak_pow::Process {
    u8 pad04[0x14 - 0x4];
    s32 logDepth;                           /* 0x14: how many events are being handled, for the log */
    u8 pad18[0x20 - 0x18];
    Puppet *puppet;                         /* 0x20: its model */
    u8 pad24[0x6B0 - 0x24];
    u32 player[2];                          /* 0x6B0: EntityHandle: the player */
    u8 pad6B8[0x6D0 - 0x6B8];
    PlayerPart *playerPart;                 /* 0x6D0: what the player answers to query("player") */
    u8 pad6D4[0x6EC - 0x6D4];
    bool alive;                             /* 0x6EC: false: the entity ends */
    u8 pad6ED[0x3010 - 0x6ED];

    PowerLoader(zak_pow::Machine *machine) throw();
    virtual ~PowerLoader() throw();
    void initialize(Entity *entity, const simd::Octaword &name, const simd::Octaword &type, const simd::Vector &position,
                    const simd::Vector &direction, const simd::Vector &scale) throw();
    s32 onHit(zak_pow::Machine *machine, Entity *source, s32 shape, const Hit *hit) throw();
    void onTouch(zak_pow::Machine *machine, Entity *other, s32 otherShape, s32 shape, const u128 &point) throw();
    bool getMatrix(zak_pow::Machine *machine, u128 point, Matrix *out) throw();
    void *query(u128 part) throw();
    bool reserve(zak_pow::Machine *machine) throw();
    void board(zak_pow::Machine *machine, const simd::Octaword *monkey, const simd::Octaword *model) throw();
};

/* The process of zak_shi_nrm, the robot with an electric shield. */
struct ShieldRobot : zak_shi::Process {
    u8 pad04[0x8 - 0x4];
    s32 logDepth;                           /* 0x08: how many events are being handled, for the log */
    u8 pad0C[0x10 - 0xC];
    Puppet *puppet;                         /* 0x10: its model */
    u8 pad14[0x68C - 0x14];
    u32 player[2];                          /* 0x68C: EntityHandle: the player */
    u8 pad694[0x6B0 - 0x694];
    PlayerPart *playerPart;                 /* 0x6B0: what the player answers to query("player") */
    u8 pad6B4[0x6C8 - 0x6B4];
    bool alive;                             /* 0x6C8: false: the entity ends */
    u8 pad6C9[0xCE0 - 0x6C9];

    ShieldRobot(zak_shi::Machine *machine) throw();
    virtual ~ShieldRobot() throw();
    void initialize(Entity *entity, const simd::Octaword &name, const simd::Octaword &type, const simd::Vector &position,
                    const simd::Vector &direction, const simd::Vector &scale) throw();
    s32 onHit(zak_shi::Machine *machine, Entity *source, s32 shape, const Hit *hit) throw();
    void onTouch(zak_shi::Machine *machine, Entity *other, s32 otherShape, s32 shape, const u128 &point) throw();
    bool getMatrix(zak_shi::Machine *machine, s32 unused, u128 point, Matrix *out) throw();
};

/* The process of the pigs zak_btk_nrm, zak_btk_hlm and zak_btk_bak. */
struct Butanko : zak_btk::Process {
    u8 pad04[0x18 - 0x4];
    s32 logDepth;                           /* 0x18: how many events are being handled, for the log */
    u8 pad1C[0x20 - 0x1C];
    Puppet *puppet;                         /* 0x20: its model */
    u8 pad24[0x774 - 0x24];
    u32 player[2];                          /* 0x774: EntityHandle: the player */
    u8 pad77C[0x7A0 - 0x77C];
    PlayerPart *playerPart;                 /* 0x7A0: what the player answers to query("player") */
    u8 pad7A4[0x7C1 - 0x7A4];
    bool alive;                             /* 0x7C1: false: the entity ends */
    u8 pad7C2[0xDA0 - 0x7C2];

    Butanko(zak_btk::Machine *machine) throw();
    virtual ~Butanko() throw();
    void initialize(Entity *entity, const simd::Octaword &name, const simd::Octaword &type, const simd::Vector &position,
                    const simd::Vector &direction, const simd::Vector &scale) throw();
    s32 onHit(zak_btk::Machine *machine, Entity *source, s32 shape, const Hit *hit) throw();
    void onTouch(zak_btk::Machine *machine, Entity *other, s32 otherShape, s32 shape, const u128 &point) throw();
    bool getMatrix(zak_btk::Machine *machine, s32 unused, u128 point, Matrix *out) throw();
    void *query(u128 part) throw();
};

/* The process of the thieves zak_dro_yel, zak_dro_gre and zak_dro_red. */
struct Thief : zak_dro::Process {
    u8 pad04[0x24 - 0x4];
    s32 logDepth;                           /* 0x24: how many events are being handled, for the log */
    u8 pad28[0x2C - 0x28];
    Puppet *puppet;                         /* 0x2C: its model */
    u8 pad30[0x6F4 - 0x30];
    u32 player[2];                          /* 0x6F4: EntityHandle: the player */
    u8 pad6FC[0x730 - 0x6FC];
    PlayerPart *playerPart;                 /* 0x730: what the player answers to query("player") */
    u8 pad734[0x750 - 0x734];
    bool alive;                             /* 0x750: false: the entity ends */
    u8 pad751[0x910 - 0x751];

    Thief(zak_dro::Machine *machine) throw();
    virtual ~Thief() throw();
    void initialize(Entity *entity, const simd::Octaword &name, const simd::Octaword &type, const simd::Vector &position,
                    const simd::Vector &direction, const simd::Vector &scale) throw();
    s32 onHit(zak_dro::Machine *machine, Entity *source, s32 shape, const Hit *hit) throw();
    void onTouch(zak_dro::Machine *machine, Entity *other, s32 otherShape, s32 shape, const u128 &point) throw();
    bool getMatrix(zak_dro::Machine *machine, s32 unused, u128 point, Matrix *out) throw();
    void *query(u128 part) throw();
};

/* The process of the flying cameras zak_kiz_cam and zak_kiz_lgt. */
struct Camera : zak_kiz::Process {
    u8 pad04[0x14 - 0x4];
    s32 logDepth;                           /* 0x14: how many events are being handled, for the log */
    u8 pad18[0x1C - 0x18];
    Puppet *puppet;                         /* 0x1C: its model */
    u8 pad20[0x758 - 0x20];
    u32 player[2];                          /* 0x758: EntityHandle: the player */
    u32 player2[2];                         /* 0x760: EntityHandle: the player once more */
    u8 pad768[0x780 - 0x768];
    PlayerPart *playerPart;                 /* 0x780: what the player answers to query("player") */
    u8 pad784[0x7EC - 0x784];
    bool alive;                             /* 0x7EC: false: the entity ends */
    u8 pad7ED[0x9B0 - 0x7ED];

    Camera(zak_kiz::Machine *machine) throw();
    virtual ~Camera() throw();
    void initialize(Entity *entity, const simd::Octaword &name, const simd::Octaword &type, const simd::Vector &position,
                    const simd::Vector &direction, const simd::Vector &scale) throw();
    s32 onHit(zak_kiz::Machine *machine, Entity *source, s32 shape, const Hit *hit) throw();
    void onTouch(zak_kiz::Machine *machine, Entity *other, s32 otherShape, s32 shape, const u128 &point) throw();
    bool getMatrix(zak_kiz::Machine *machine, s32 unused, u128 point, Matrix *out) throw();
    void *query(u128 part) throw();
};

/* The process of zak_srb_nrm, the robot with a monkey in it. */
struct MonkeyRobot : zak_srb_nrm::Process {
    u8 pad04[0x30 - 0x4];
    s32 logDepth;                           /* 0x30: how many events are being handled, for the log */
    u8 pad34[0x38 - 0x34];
    Puppet *puppet;                         /* 0x38: its model */
    u8 pad3C[0x77C - 0x3C];
    u32 player[2];                          /* 0x77C: EntityHandle: the player */
    u8 pad784[0x7A0 - 0x784];
    PlayerPart *playerPart;                 /* 0x7A0: what the player answers to query("player") */
    u8 pad7A4[0x3F10 - 0x7A4];

    MonkeyRobot(zak_srb_nrm::Machine *machine) throw();
    virtual ~MonkeyRobot() throw();
    void initialize(Entity *entity, const simd::Octaword &name, const simd::Octaword &type, const simd::Vector &position,
                    const simd::Vector &direction, const simd::Vector &scale) throw();
    s32 onHit(zak_srb_nrm::Machine *machine, Entity *source, s32 shape, const Hit *hit) throw();
    void onTouch(zak_srb_nrm::Machine *machine, Entity *other, s32 otherShape, s32 shape, const u128 &point) throw();
    bool getMatrix(zak_srb_nrm::Machine *machine, s32 unused, u128 point, Matrix *out) throw();
    void *query(u128 part) throw();
};

/* The process of zak_ape_ufo, a monkey in a flying saucer. */
struct MonkeyUfo : zak_ape_ufo::Process {
    u8 pad04[0x18 - 0x4];
    s32 logDepth;                           /* 0x18: how many events are being handled, for the log */
    u8 pad1C[0x24 - 0x1C];
    Puppet *puppet;                         /* 0x24: its model */
    u8 pad28[0x6BC - 0x28];
    u32 player[2];                          /* 0x6BC: EntityHandle: the player */
    u8 pad6C4[0x6E0 - 0x6C4];
    PlayerPart *playerPart;                 /* 0x6E0: what the player answers to query("player") */
    u8 pad6E4[0x702 - 0x6E4];
    bool alive;                             /* 0x702: false: the entity ends */
    u8 pad703[0x19A0 - 0x703];

    MonkeyUfo(zak_ape_ufo::Machine *machine) throw();
    virtual ~MonkeyUfo() throw();
    void initialize(Entity *entity, const simd::Octaword &name, const simd::Octaword &type, const simd::Vector &position,
                    const simd::Vector &direction, const simd::Vector &scale) throw();
    s32 onHit(zak_ape_ufo::Machine *machine, Entity *source, s32 shape, const Hit *hit) throw();
    void onTouch(zak_ape_ufo::Machine *machine, Entity *other, s32 otherShape, s32 shape, const u128 &point) throw();
    bool getMatrix(zak_ape_ufo::Machine *machine, s32 unused, u128 point, Matrix *out) throw();
    void *query(u128 part) throw();
};

/*
 * What an enemy has as one member: the state machine, the process that it moves, and the tracer that writes its log.
 */
struct GroundGeneratorMachine : zak_gen::Machine {
    u8 pad0C[0x10 - 0xC];
    GroundGenerator self __attribute__((aligned(16)));/* 0x10 */
    zak_gen::LogTracer log;                     /* 0x930 */

    GroundGeneratorMachine() throw();
    s32 onHit(Entity *source, const s32 &shape, const Hit *hit) { return self.onHit(this, source, shape, hit); }
    void onTouch(Entity *other, s32 otherShape, s32 shape, const u128 &point) { self.onTouch(this, other, otherShape, shape, point); }
    void start() { process = &self; process->start(this); }
    void interact() { process->interact(this); }
    void update() { process->update(this); }
    void preDraw() { process->preDraw(this); }
};

struct SkyGeneratorMachine : zak_gen::Machine {
    u8 pad0C[0x10 - 0xC];
    SkyGenerator self __attribute__((aligned(16)));/* 0x10 */
    zak_gen::SkyLogTracer log;                  /* 0x3030 */

    SkyGeneratorMachine() throw();
    s32 onHit(Entity *source, const s32 &shape, const Hit *hit) { return self.onHit(this, source, shape, hit); }
    void onTouch(Entity *other, s32 otherShape, s32 shape, const u128 &point) { self.onTouch(this, other, otherShape, shape, point); }
    void start() { process = &self; process->start(this); }
    void interact() { process->interact(this); }
    void update() { process->update(this); }
    void preDraw() { process->preDraw(this); }
};

struct ElephantMachine : zak_zou::Machine {
    u8 pad0C[0x10 - 0xC];
    Elephant self __attribute__((aligned(16))); /* 0x10 */
    zak_zou::LogTracer log;                     /* 0x35E0 */

    ElephantMachine() throw();
    s32 onHit(Entity *source, const s32 &shape, const Hit *hit) { return self.onHit(this, source, shape, hit); }
    void onTouch(Entity *other, s32 otherShape, s32 shape, const u128 &point) { self.onTouch(this, other, otherShape, shape, point); }
    void board(const simd::Octaword *monkey, const simd::Octaword *model) { self.board(this, monkey, model); }
    void interact() { process->interact(this); }
    void update() { process->update(this); }
    void preDraw() { process->preDraw(this); }
};

struct PowerLoaderMachine : zak_pow::Machine {
    u8 pad0C[0x10 - 0xC];
    PowerLoader self __attribute__((aligned(16)));/* 0x10 */
    zak_pow::LogTracer log;                     /* 0x3020 */

    PowerLoaderMachine() throw();
    s32 onHit(Entity *source, const s32 &shape, const Hit *hit) { return self.onHit(this, source, shape, hit); }
    void onTouch(Entity *other, s32 otherShape, s32 shape, const u128 &point) { self.onTouch(this, other, otherShape, shape, point); }
    void board(const simd::Octaword *monkey, const simd::Octaword *model) { self.board(this, monkey, model); }
    bool reserve() { return self.reserve(this); }
    void interact() { process->interact(this); }
    void update() { process->update(this); }
    void preDraw() { process->preDraw(this); }
};

struct ShieldRobotMachine : zak_shi::Machine {
    u8 pad0C[0x10 - 0xC];
    ShieldRobot self __attribute__((aligned(16)));/* 0x10 */
    zak_shi::LogTracer log;                     /* 0xCF0 */

    ShieldRobotMachine() throw();
    s32 onHit(Entity *source, const s32 &shape, const Hit *hit) { return self.onHit(this, source, shape, hit); }
    void onTouch(Entity *other, s32 otherShape, s32 shape, const u128 &point) { self.onTouch(this, other, otherShape, shape, point); }
    void interact() { process->interact(this); }
    void update() { process->update(this); }
    void preDraw() { process->preDraw(this); }
};

struct ButankoMachine : zak_btk::Machine {
    u8 pad0C[0x10 - 0xC];
    Butanko self __attribute__((aligned(16)));  /* 0x10 */
    zak_btk::LogTracer log;                     /* 0xDB0 */

    ButankoMachine() throw();
    s32 onHit(Entity *source, const s32 &shape, const Hit *hit) { return self.onHit(this, source, shape, hit); }
    void onTouch(Entity *other, s32 otherShape, s32 shape, const u128 &point) { self.onTouch(this, other, otherShape, shape, point); }
    void interact() { process->interact(this); }
    void update() { process->update(this); }
    void preDraw() { process->preDraw(this); }
};

struct ThiefMachine : zak_dro::Machine {
    u8 pad0C[0x10 - 0xC];
    Thief self __attribute__((aligned(16)));    /* 0x10 */
    zak_dro::LogTracer log;                     /* 0x920 */

    ThiefMachine() throw();
    s32 onHit(Entity *source, const s32 &shape, const Hit *hit) { return self.onHit(this, source, shape, hit); }
    void onTouch(Entity *other, s32 otherShape, s32 shape, const u128 &point) { self.onTouch(this, other, otherShape, shape, point); }
    void interact() { process->interact(this); }
    void update() { process->update(this); }
    void preDraw() { process->preDraw(this); }
};

struct CameraMachine : zak_kiz::Machine {
    u8 pad0C[0x10 - 0xC];
    Camera self __attribute__((aligned(16)));   /* 0x10 */
    zak_kiz::LogTracer log;                     /* 0x9C0 */

    CameraMachine() throw();
    s32 onHit(Entity *source, const s32 &shape, const Hit *hit) { return self.onHit(this, source, shape, hit); }
    void onTouch(Entity *other, s32 otherShape, s32 shape, const u128 &point) { self.onTouch(this, other, otherShape, shape, point); }
    void interact() { process->interact(this); }
    void update() { process->update(this); }
    void preDraw() { process->preDraw(this); }
};

struct MonkeyRobotMachine : zak_srb_nrm::Machine {
    u8 pad0C[0x10 - 0xC];
    MonkeyRobot self __attribute__((aligned(16)));/* 0x10 */
    zak_srb_nrm::LogTracer log;                 /* 0x3F20 */

    MonkeyRobotMachine() throw();
    s32 onHit(Entity *source, const s32 &shape, const Hit *hit) { return self.onHit(this, source, shape, hit); }
    void onTouch(Entity *other, s32 otherShape, s32 shape, const u128 &point) { self.onTouch(this, other, otherShape, shape, point); }
    void interact() { process->interact(this); }
    void update() { process->update(this); }
    void preDraw() { process->preDraw(this); }
};

struct MonkeyUfoMachine : zak_ape_ufo::Machine {
    u8 pad0C[0x10 - 0xC];
    MonkeyUfo self __attribute__((aligned(16)));/* 0x10 */
    zak_ape_ufo::LogTracer log;                 /* 0x19B0 */

    MonkeyUfoMachine() throw();
    s32 onHit(Entity *source, const s32 &shape, const Hit *hit) { return self.onHit(this, source, shape, hit); }
    void onTouch(Entity *other, s32 otherShape, s32 shape, const u128 &point) { self.onTouch(this, other, otherShape, shape, point); }
    void interact() { process->interact(this); }
    void update() { process->update(this); }
    void preDraw() { process->preDraw(this); }
};

} // namespace enemy
struct EnemyEntity;

/* "monkey_ride": the monkeys look for enemies that they can get into. */
struct RideInterface {
    virtual bool reserve() = 0;         /* 0x00: false if somebody has it already */
    virtual void board(const simd::Octaword *monkey, const simd::Octaword *model) = 0;      /* 0x04 */
};

/* The parts "enemy" and "generator" of the two producers. Both parts take the same options. */
struct EnemyEntity_zak_gen_nrm;
struct EnemyEntity_zak_gen_sky;

struct GroundGeneratorEnemyPart : EnemyInterface {
    EnemyEntity_zak_gen_nrm *owner;

    GroundGeneratorEnemyPart(EnemyEntity_zak_gen_nrm *enemy) : owner(enemy) {}

    virtual s32 getReturnCode() { return 0; }
    virtual const simd::Octaword *getType();
    virtual void setOptions(s32 count, const EnemyOption *options);
    virtual void setGenerator(void *generator) {}
    virtual void setListener(void *listener) {}
    virtual void *getListener() { return 0; }
    virtual void attack(s32 kind);
    virtual void start();
    virtual void remove(bool kill) {}
    virtual void hold(bool held) {}
    virtual bool isHeld() { return false; }
    virtual Puppet *getPuppet() { return 0; }
    virtual const simd::Octaword *getPlace();
    virtual void encounter() {}
    virtual void *getMembers(s32 *count) { return 0; }
    virtual s32 getMemberCount() { return 0; }
};

struct GroundGeneratorPart : GeneratorInterface {
    EnemyEntity_zak_gen_nrm *owner;

    GroundGeneratorPart(EnemyEntity_zak_gen_nrm *enemy) : owner(enemy) {}

    virtual void setOptions(s32 count, const EnemyOption *options);
    virtual void removeOne();
    virtual s32 getCount();
    virtual void make(s32 count);
    virtual void makeNow(s32 count);
    virtual void setListener(void *listener);
};

struct SkyGeneratorEnemyPart : EnemyInterface {
    EnemyEntity_zak_gen_sky *owner;

    SkyGeneratorEnemyPart(EnemyEntity_zak_gen_sky *enemy) : owner(enemy) {}

    virtual s32 getReturnCode() { return 0; }
    virtual const simd::Octaword *getType();
    virtual void setOptions(s32 count, const EnemyOption *options);
    virtual void setGenerator(void *generator) {}
    virtual void setListener(void *listener) {}
    virtual void *getListener() { return 0; }
    virtual void attack(s32 kind);
    virtual void start();
    virtual void remove(bool kill) {}
    virtual void hold(bool held) {}
    virtual bool isHeld() { return false; }
    virtual Puppet *getPuppet() { return 0; }
    virtual const simd::Octaword *getPlace();
    virtual void encounter() {}
    virtual void *getMembers(s32 *count) { return 0; }
    virtual s32 getMemberCount() { return 0; }
};

struct SkyGeneratorPart : GeneratorInterface {
    EnemyEntity_zak_gen_sky *owner;

    SkyGeneratorPart(EnemyEntity_zak_gen_sky *enemy) : owner(enemy) {}

    virtual void setOptions(s32 count, const EnemyOption *options);
    virtual void removeOne();
    virtual s32 getCount();
    virtual void make(s32 count);
    virtual void makeNow(s32 count);
    virtual void setListener(void *listener);
};

/* The part "enemy" of the robot with the shield: it only knows its type. */
struct EnemyEntity_zak_shi_nrm;

struct ShieldRobotEnemyPart : EnemyInterface {
    EnemyEntity_zak_shi_nrm *owner;

    ShieldRobotEnemyPart(EnemyEntity_zak_shi_nrm *enemy) : owner(enemy) {}

    virtual s32 getReturnCode() { return 0; }
    virtual const simd::Octaword *getType();
    virtual void setOptions(s32 count, const EnemyOption *options) {}
    virtual void setGenerator(void *generator) {}
    virtual void setListener(void *listener) {}
    virtual void *getListener() { return 0; }
    virtual void attack(s32 kind) {}
    virtual void start() {}
    virtual void remove(bool kill) {}
    virtual void hold(bool held) {}
    virtual bool isHeld() { return false; }
    virtual Puppet *getPuppet() { return 0; }
    virtual const simd::Octaword *getPlace();
    virtual void encounter() {}
    virtual void *getMembers(s32 *count) { return 0; }
    virtual s32 getMemberCount() { return 0; }
};

/* "monkey_ride" of the elephants and of the power loader. */
struct EnemyEntity_zak_zou_nrm;
struct EnemyEntity_zak_pow_nrm;

struct ElephantRidePart : RideInterface {
    EnemyEntity_zak_zou_nrm *owner;

    ElephantRidePart(EnemyEntity_zak_zou_nrm *enemy) : owner(enemy) {}

    virtual bool reserve();
    virtual void board(const simd::Octaword *monkey, const simd::Octaword *model);
};

struct PowerLoaderRidePart : RideInterface {
    EnemyEntity_zak_pow_nrm *owner;

    PowerLoaderRidePart(EnemyEntity_zak_pow_nrm *enemy) : owner(enemy) {}

    virtual bool reserve();
    virtual void board(const simd::Octaword *monkey, const simd::Octaword *model);
};

/* A switch, as every object has it that others can wait for (TriggerPart in game/entity/parts.h). */
struct Trigger {
    bool on;                /* 0x04 */
    s32 unknown_08;         /* 0x08: 9 */
    s32 unknown_0C;         /* 0x0C: 9 */
    s32 count;              /* 0x10: 0 */
    bool next;              /* 0x14 */

    Trigger() throw() { begin(unknown_08, unknown_0C, on, count, next); }
    /* matching device: the members by reference, or their addresses are worked out from the part and not from the object. */
    static void begin(s32 &first, s32 &second, bool &on, s32 &count, bool &next)
    {
        second = 9;
        first = 9;
        on = false;
        count = 0;
        next = false;
    }
    virtual void set(bool on) = 0;
    virtual ~Trigger() throw() {}
};

/* "Trigger" of the elephants: is on once the process says so. Nobody can set it from outside. */
struct ElephantTriggerPart : Trigger {
    virtual void set(bool on) {}
    virtual ~ElephantTriggerPart() throw();
};

/* The same of the robot of a monkey (table 0x006A8658). */
struct MonkeyRobotTriggerPart : Trigger {
    virtual void set(bool on) {}
    virtual ~MonkeyRobotTriggerPart() throw();
};

/* The neighbours of an enemy in the list of all enemies. The list is a ring. */
struct EnemyLink {
    EnemyEntity *previous, *next;

    EnemyLink() throw();                /* 0, 0: in no list */
    ~EnemyLink() throw();               /* does nothing */
};

/* A part that only leads back to the object: others ask for it to see of which kind an enemy is. */
struct OwnerPart {
    Entity *owner;

    OwnerPart(Entity *entity) : owner(entity) {}
};

/* The name of the type: "zak_btk_nrm". simd::Octaword with its constructors; the second one is Octaword_fromText. */
struct EnemyType : simd::Octaword {
    EnemyType() {}
    EnemyType(const simd::Octaword &other) : simd::Octaword(other) {}
    EnemyType(const char *text) throw();
};

/* "enemy_system": with it one gets from an enemy to the next one in the list. */
struct EnemySystem {
    virtual EnemyEntity *next();        /* 0 after the last one */
    EnemyEntity *owner;

    EnemySystem(EnemyEntity *enemy) : owner(enemy) {}
};

/*
 * An enemy that stands in the list of all enemies. The virtual functions of Entity pass the calls on to the ones that begin with do.
 */
struct EnemyEntity : Entity {
    EnemyLink link;                     /* 0x58 */
    EnemySystem system;                 /* 0x60 */

    EnemyEntity(const char *className, s32 size, const simd::Octaword &name, s32 kind) throw();
    virtual ~EnemyEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onKill();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();

    virtual void *doQuery(u128 part) { return 0; }                      /* 0x2C: other parts than "enemy_system" */
    virtual void doPreDraw() {}                                         /* 0x30 */
    virtual void doInteract() {}                                        /* 0x34 */
    virtual void doUpdate() {}                                          /* 0x38 */
    virtual s32 doOnHit(Entity *source, s32 shape, const Hit *hit) { return 0; }                    /* 0x3C */
    virtual void doOnTouch(Entity *other, s32 otherShape, s32 shape, u128 point) {}                 /* 0x40 */
    virtual bool doGetMatrix(u128 point, Matrix *out) { return false; } /* 0x44 */
    virtual void doOnKill() {}                                          /* 0x48 */
};

/* The list of all enemies that are below EnemyEntity. */
struct EnemyList {
    virtual EnemyLink *linkOf(EnemyEntity *enemy);
    EnemyEntity *first;

    EnemyList() : first(0) {}
    void append(EnemyEntity *enemy);
    EnemyEntity *next(EnemyEntity *enemy);      /* enemy 0: the first one; 0 after the last one */
    void remove(EnemyEntity *enemy);
};
EnemyList *getEnemyList();

/* The object for the type "manager" (manager.h): no enemy itself. */
struct EnemyEntity_manager : Entity {
    u8 pad58[0x60 - 0x58];
    EnemyManager manager;               /* 0x60 */
    bool fresh;                         /* 0x150 */
    u8 pad151[0x160 - 0x151];

    EnemyEntity_manager(const simd::Octaword &name) throw();
    virtual ~EnemyEntity_manager() throw();
    virtual void *query(u128 part);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};

/* Shows pictures from a list of files, two at a time. */
struct PictureShow {
    s32 unknown_00, unknown_04;

    PictureShow() { begin(unknown_00, unknown_04); }
    static void begin(s32 &first, s32 &second) { first = 0; second = 0; }  /* matching device: see Trigger */
    ~PictureShow() throw();
    void initialize(Entity *entity, const simd::Vector &position, const simd::Vector &direction, const simd::Vector &scale) throw();
    void preDraw();
    void interact();
    void update();
};

/* The object for the type "test". */
struct EnemyEntity_test : Entity {
    PictureShow show;                   /* 0x58 */
    bool fresh;                         /* 0x60 */

    EnemyEntity_test(const simd::Octaword &name, const simd::Vector &position, const simd::Vector &direction, const simd::Vector &scale) throw();
    virtual ~EnemyEntity_test() throw();
    virtual void *query(u128 part);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};

/* Zak_gen_nrm, which lets other enemies come out of its body. */
struct EnemyEntity_zak_gen_nrm : Entity {
    GroundGeneratorEnemyPart enemyPart;               /* 0x58: "enemy" */
    GroundGeneratorPart generatorPart;          /* 0x60: "generator" */
    u8 pad68[0x70 - 0x68];
    EnemyType type;                             /* 0x70 */
    enemy::GroundGeneratorMachine machine;      /* 0x90 */
    bool fresh;                                 /* 0x9D0: nothing has been called yet */

    EnemyEntity_zak_gen_nrm(const simd::Octaword &name, const char *type, const simd::Vector &position, const simd::Vector &direction,
                            const simd::Vector &scale) throw();
    virtual ~EnemyEntity_zak_gen_nrm() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();

    /* In the first frame: the process gets to know the player. */
    void meetPlayer()
    {
        EntityHandle player(getPlayer());
        EntityHandle_assign((EntityHandle *)machine.self.player, player.object);
    }
};

/* Zak_gen_sky, which flies and drops other enemies. */
struct EnemyEntity_zak_gen_sky : Entity {
    SkyGeneratorEnemyPart enemyPart;            /* 0x58: "enemy" */
    SkyGeneratorPart generatorPart;       /* 0x60: "generator" */
    u8 pad68[0x70 - 0x68];
    EnemyType type;                             /* 0x70 */
    enemy::SkyGeneratorMachine machine;         /* 0x90 */
    bool fresh;                                 /* 0x30D0: nothing has been called yet */

    EnemyEntity_zak_gen_sky(const simd::Octaword &name, const char *type, const simd::Vector &position, const simd::Vector &direction,
                            const simd::Vector &scale) throw();
    virtual ~EnemyEntity_zak_gen_sky() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();

    /* In the first frame: the process gets to know the player. */
    void meetPlayer()
    {
        EntityHandle player(getPlayer());
        EntityHandle_assign((EntityHandle *)machine.self.player, player.object);
    }
};

/* The elephants zak_zou_nrm and zak_zou_man. */
struct EnemyEntity_zak_zou_nrm : Entity {
    OwnerPart elephantPart;                     /* 0x58: "enemy_elephant" */
    ElephantRidePart ridePart;                  /* 0x5C: "monkey_ride" */
    ElephantTriggerPart triggerPart;            /* 0x64: "Trigger" */
    u8 pad7C[0x80 - 0x7C];
    EnemyType type;                             /* 0x80 */
    enemy::ElephantMachine machine;             /* 0xA0 */
    bool fresh;                                 /* 0x3690: nothing has been called yet */

    EnemyEntity_zak_zou_nrm(const simd::Octaword &name, const char *type, const simd::Vector &position, const simd::Vector &direction,
                            const simd::Vector &scale) throw();
    virtual ~EnemyEntity_zak_zou_nrm() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();

    /* In the first frame: the process gets to know the player. */
    void meetPlayer()
    {
        EntityHandle player(getPlayer());
        EntityHandle_assign((EntityHandle *)machine.self.player, player.object);
        machine.self.playerPart = (PlayerPart *)EntityHandle_get(&player)->query(enemy_NAME_player);
        EntityHandle copy(player);
        EntityHandle_assign((EntityHandle *)machine.self.player2, copy.object);
    }
};

/* Zak_pow_nrm, the walking machine that a monkey drives. */
struct EnemyEntity_zak_pow_nrm : EnemyEntity {
    OwnerPart powerLoaderPart;                  /* 0x68: "enemy_powloader" */
    PowerLoaderRidePart ridePart;               /* 0x6C: "monkey_ride" */
    u8 pad74[0x80 - 0x74];
    EnemyType type;                             /* 0x80 */
    enemy::PowerLoaderMachine machine;          /* 0xA0 */
    bool fresh;                                 /* 0x30D0: nothing has been called yet */

    EnemyEntity_zak_pow_nrm(const simd::Octaword &name, const char *type, const simd::Vector &position, const simd::Vector &direction,
                            const simd::Vector &scale) throw();
    virtual ~EnemyEntity_zak_pow_nrm() throw();
    virtual void *doQuery(u128 part);
    virtual bool doGetMatrix(u128 point, Matrix *out);
    virtual void doOnTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 doOnHit(Entity *source, s32 shape, const Hit *hit);
    virtual void doPreDraw();
    virtual void doInteract();
    virtual void doUpdate();

    /* In the first frame: the process gets to know the player. */
    void meetPlayer()
    {
        EntityHandle player(getPlayer());
        EntityHandle_assign((EntityHandle *)machine.self.player, player.object);
        machine.self.playerPart = (PlayerPart *)EntityHandle_get(&player)->query(enemy_NAME_player);
    }
};

/* Zak_shi_nrm, the robot with an electric shield. */
struct EnemyEntity_zak_shi_nrm : EnemyEntity {
    ShieldRobotEnemyPart enemyPart;             /* 0x68: "enemy" */
    OwnerPart shieldPart;                       /* 0x70: "enemy_shield" */
    u8 pad74[0x80 - 0x74];
    EnemyType type;                             /* 0x80 */
    enemy::ShieldRobotMachine machine;          /* 0xA0 */
    bool fresh;                                 /* 0xDA0: nothing has been called yet */

    EnemyEntity_zak_shi_nrm(const simd::Octaword &name, const char *type, const simd::Vector &position, const simd::Vector &direction,
                            const simd::Vector &scale) throw();
    virtual ~EnemyEntity_zak_shi_nrm() throw();
    virtual void *doQuery(u128 part);
    virtual bool doGetMatrix(u128 point, Matrix *out);
    virtual void doOnTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 doOnHit(Entity *source, s32 shape, const Hit *hit);
    virtual void doPreDraw();
    virtual void doInteract();
    virtual void doUpdate();

    /* In the first frame: the process gets to know the player. */
    void meetPlayer()
    {
        EntityHandle player(getPlayer());
        EntityHandle_assign((EntityHandle *)machine.self.player, player.object);
        machine.self.playerPart = (PlayerPart *)EntityHandle_get(&player)->query(enemy_NAME_player);
    }
};

/* The pigs zak_btk_nrm, zak_btk_hlm and zak_btk_bak. */
struct EnemyEntity_zak_btk_nrm : EnemyEntity {
    OwnerPart butankoPart;                      /* 0x68: "enemy_butanko" */
    u8 pad6C[0x70 - 0x6C];
    EnemyType type;                             /* 0x70 */
    enemy::ButankoMachine machine;              /* 0x90 */
    bool fresh;                                 /* 0xE50: nothing has been called yet */

    EnemyEntity_zak_btk_nrm(const simd::Octaword &name, const char *type, const simd::Vector &position, const simd::Vector &direction,
                            const simd::Vector &scale) throw();
    virtual ~EnemyEntity_zak_btk_nrm() throw();
    virtual void *doQuery(u128 part);
    virtual bool doGetMatrix(u128 point, Matrix *out);
    virtual void doOnTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 doOnHit(Entity *source, s32 shape, const Hit *hit);
    virtual void doPreDraw();
    virtual void doInteract();
    virtual void doUpdate();

    /* In the first frame: the process gets to know the player. */
    void meetPlayer()
    {
        EntityHandle player(getPlayer());
        EntityHandle_assign((EntityHandle *)machine.self.player, player.object);
        machine.self.playerPart = (PlayerPart *)EntityHandle_get(&player)->query(enemy_NAME_player);
    }
};

/* The thieves zak_dro_yel, zak_dro_gre and zak_dro_red. */
struct EnemyEntity_zak_dro_yel : EnemyEntity {
    OwnerPart thiefPart;                        /* 0x68: "enemy_thief" */
    u8 pad6C[0x70 - 0x6C];
    EnemyType type;                             /* 0x70 */
    enemy::ThiefMachine machine;                /* 0x90 */
    bool fresh;                                 /* 0x9C0: nothing has been called yet */

    EnemyEntity_zak_dro_yel(const simd::Octaword &name, const char *type, const simd::Vector &position, const simd::Vector &direction,
                            const simd::Vector &scale) throw();
    virtual ~EnemyEntity_zak_dro_yel() throw();
    virtual void *doQuery(u128 part);
    virtual bool doGetMatrix(u128 point, Matrix *out);
    virtual void doOnTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 doOnHit(Entity *source, s32 shape, const Hit *hit);
    virtual void doPreDraw();
    virtual void doInteract();
    virtual void doUpdate();

    /* In the first frame: the process gets to know the player. */
    void meetPlayer()
    {
        EntityHandle player(getPlayer());
        EntityHandle_assign((EntityHandle *)machine.self.player, player.object);
        machine.self.playerPart = (PlayerPart *)EntityHandle_get(&player)->query(enemy_NAME_player);
    }
};

/* The flying cameras zak_kiz_cam and zak_kiz_lgt. */
struct EnemyEntity_zak_kiz_cam : Entity {
    OwnerPart cameraPart;                       /* 0x58: "enemy_camera" */
    u8 pad5C[0x60 - 0x5C];
    EnemyType type;                             /* 0x60 */
    enemy::CameraMachine machine;               /* 0x80 */
    bool fresh;                                 /* 0xA50: nothing has been called yet */

    EnemyEntity_zak_kiz_cam(const simd::Octaword &name, const char *type, const simd::Vector &position, const simd::Vector &direction,
                            const simd::Vector &scale) throw();
    virtual ~EnemyEntity_zak_kiz_cam() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();

    /* In the first frame: the process gets to know the player. */
    void meetPlayer()
    {
        EntityHandle player(getPlayer());
        EntityHandle_assign((EntityHandle *)machine.self.player, player.object);
        EntityHandle_assign((EntityHandle *)machine.self.player2, player.object);
        machine.self.playerPart = (PlayerPart *)EntityHandle_get(&player)->query(enemy_NAME_player);
    }
};

/* Zak_srb_nrm, the robot with a monkey in it. */
struct EnemyEntity_zak_srb_nrm : Entity {
    u8 pad58[0x60 - 0x58];
    enemy::MonkeyRobotMachine machine;          /* 0x60 */
    bool fresh;                                 /* 0x3F90: nothing has been called yet */

    EnemyEntity_zak_srb_nrm(const simd::Octaword &name, const char *type, const simd::Vector &position, const simd::Vector &direction,
                            const simd::Vector &scale) throw();
    virtual ~EnemyEntity_zak_srb_nrm() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();

    /* In the first frame: the process gets to know the player. */
    void meetPlayer()
    {
        EntityHandle player(getPlayer());
        EntityHandle_assign((EntityHandle *)machine.self.player, player.object);
        machine.self.playerPart = (PlayerPart *)EntityHandle_get(&player)->query(enemy_NAME_player);
    }
};

/* Zak_ape_ufo, a monkey in a flying saucer. */
struct EnemyEntity_zak_ape_ufo : Entity {
    u8 pad58[0x60 - 0x58];
    enemy::MonkeyUfoMachine machine;            /* 0x60 */
    bool fresh;                                 /* 0x1A20: nothing has been called yet */

    EnemyEntity_zak_ape_ufo(const simd::Octaword &name, const char *type, const simd::Vector &position, const simd::Vector &direction,
                            const simd::Vector &scale) throw();
    virtual ~EnemyEntity_zak_ape_ufo() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();

    /* In the first frame: the process gets to know the player. */
    void meetPlayer()
    {
        EntityHandle player(getPlayer());
        EntityHandle_assign((EntityHandle *)machine.self.player, player.object);
        machine.self.playerPart = (PlayerPart *)EntityHandle_get(&player)->query(enemy_NAME_player);
    }
};

/* The enemy with the settings zak_sky_nrm; its type is called "base". */
struct EnemyEntity_base : EnemyEntity {
    u8 pad68[0x70 - 0x68];
    enemy::SkyEnemyMachine machine;             /* 0x70 */
    bool fresh;                                 /* 0xC60: nothing has been called yet */

    EnemyEntity_base(const simd::Octaword &name, const char *type, const simd::Vector &position, const simd::Vector &direction,
                     const simd::Vector &scale) throw();
    virtual ~EnemyEntity_base() throw();
    virtual void *doQuery(u128 part);
    virtual bool doGetMatrix(u128 point, Matrix *out);
    virtual void doOnTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 doOnHit(Entity *source, s32 shape, const Hit *hit);
    virtual void doPreDraw();
    virtual void doInteract();
    virtual void doUpdate();

    /* In the first frame: the process gets to know the player. */
    void meetPlayer()
    {
        EntityHandle player(getPlayer());
        EntityHandle_assign(&machine.self.player, player.object);
        machine.self.playerPart = (PlayerPart *)EntityHandle_get(&player)->query(enemy_NAME_player);
    }
};

#endif
