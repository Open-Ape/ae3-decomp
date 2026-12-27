#ifndef GAME_ENEMIES_GND_ENEMY_H
#define GAME_ENEMIES_GND_ENEMY_H

/*
 * GroundEnemy: what an enemy on foot (zak_gnd_..., EnemyEntity_default) is made of: its settings, model and motions, its life, whom it
 * looks at, and the parts of its model that move by themselves. What it does is decided by its GroundBehavior (GroundBehavior.h), which
 * GroundEnemy_createBehavior makes; the two always belong together.
 *
 * The entity has a GroundEnemy as a member (at 0xD0) and passes hits on to it.
 */
#include "game/entity.h"
#include "game/enemies/clut_animation.h"
#include "game/enemies/enemy_matrix.h"
#include "game/enemies/gnd_states.h"
#include "game/enemies/navigation_walkers.h"
#include "game/enemies/puppet.h"
#include "game/enemies/settings.h"
#include "game/enemies/zenmai.h"

struct AnimClip;
struct StagePoint;
struct EnemyPart;
struct EntityHandle;

extern "C" {
void EntityHandle_destruct(EntityHandle *self) throw();
void EntityHandle_assign(EntityHandle *self, Entity *object) throw();
s32 EntityHandle_isValid(const EntityHandle *self) throw();
Entity *EntityHandle_get(EntityHandle *self);                  /* EntityHandle_get: the object, 0 if it is gone */
extern u64 D_006A2F28;                                      /* the number of the next hit */
}

namespace enemy {

struct GroundBehavior;

/* An EntityHandle: a counted reference to an object that may go away meanwhile. */
struct EntityLink {
    Entity *object;
    s32 generation;

    EntityLink() throw() : object(0) {}
    ~EntityLink() throw() { EntityHandle_destruct((EntityHandle *)this); }
    void set(Entity *target) { EntityHandle_assign((EntityHandle *)this, target); }
    s32 isValid() const { return EntityHandle_isValid((const EntityHandle *)this); }
    Entity *get() const { return EntityHandle_get((EntityHandle *)this); }
};

static inline bool isAlive(const Entity *entity) { return (u32)entity->state < ENTITY_DEAD; }

/* The motions of an enemy. A table on the disc (animation_exdb of its profile) says which one it has for each purpose, and these
 * are the names of the purposes there. */
enum Motion {
    MOTION_INIT = 0,
    MOTION_DORMANT = 1,     /* lies in ambush */
    MOTION_IDLE = 2,
    MOTION_WALK = 3,
    MOTION_RUN = 4,
    MOTION_FIND = 5,        /* has noticed the player */
    MOTION_APPROACH = 6,
    MOTION_ATTACK = 7,
    MOTION_ATTACK_SP = 8,
    MOTION_ESCAPE = 9,
    MOTION_KNOCKBACK = 10,
    MOTION_HITSTOP = 11,    /* stands still for a moment after a hit */
    MOTION_DAMAGE = 12,
    MOTION_DIE = 13,
    MOTION_DAMAGE_WP = 14,
    MOTION_SEARCH = 15,
    MOTION_APPEARANCE = 16,
    MOTION_LEAVE = 17,
    MOTION_JUMP = 18,
    MOTION_JUMP_Q = 19,     /* jumps into the scene */
    MOTION_JUMP_L = 20,
    MOTION_JUMP_R = 21,
    MOTION_PROVOKE = 22,
    MOTION_LOOK = 23,       /* stops and looks around */
    MOTION_TUMBLE = 24,
    MOTION_DANCE = 25,
    MOTION_FINISH = 26,     /* a member of a marching group has reached a point of the way */
    MOTION_SPIN = 27        /* spins after a hit in place of falling */
};

/* The table of the motions, read from the disc. */
struct MotionTable {
    u8 pad00[0x38];
    const AnimClip **clips;             /* 0x38: in the order of enum Motion */
    s32 count;                          /* 0x3C */

    const AnimClip *get(s32 number) const { return number < count ? clips[number] : 0; }
};

/* A hit that is kept. At first it is empty, but has a number of its own. */
struct EnemyHit : Hit {
    EnemyHit()
    {
        power = 0.0f;
        *(u128 *)&direction = 0;
        *(u128 *)&position = 0;
        kind = 0;
        serial = D_006A2F28++;
    }
};

/* The last eight hits. A blow can touch several shapes of an enemy, and it lasts for some frames, but it counts once. */
struct HitHistory {
    EnemyHit hits[8];
    s32 next;                           /* 0x280: the place for the next one */

    HitHistory() throw();
};                                      /* 0x290 */

/*
 * The parts of a model that the commands in its motion files move. Each one is a node of the model; the commands
 * say which. Their functions are in other files; here only their size counts.
 */
struct ZenmaiPart : Zenmai {
    ZenmaiPart() throw();
};

struct DrillPart {                      /* "Drill": turns, and can become larger */
    Puppet *puppet;                     /* 0x00: 0 without this part */
    s32 node;
    b8 isShown;                         /* 0x08 */
    b8 unknown_09;
    u8 pad0A[0x1C - 0x0A];

    DrillPart() : puppet(0), unknown_09(false) {}
};                                      /* 0x1C */

struct ScopePart {                      /* "Scope": turns */
    Puppet *puppet;
    u8 pad04[0x10 - 0x04];
    EnemyMatrix rest;                   /* 0x10: the node at the beginning */
    s32 unknown_50;                     /* 0x50 */
    u8 pad54[0x60 - 0x54];

    ScopePart() : puppet(0), unknown_50(0) {}
};                                      /* 0x60 */

struct PunchPart {                      /* "Punch": can only be shown and hidden */
    Puppet *puppet;
    s32 node;
    b8 isShown;                         /* 0x08 */
    b8 unknown_09;

    PunchPart() : puppet(0), unknown_09(false) {}
};                                      /* 0x0C */

struct PropellerPart {                  /* "Propel": turns */
    Puppet *puppet;
    s32 node;
    b8 isShown;                         /* 0x08 */
    b8 isComposite;                     /* 0x09: the command "composit"; what it changes is not known */
    u8 pad0A[0x10 - 0x0A];
    EnemyMatrix rest;                   /* 0x10 */
    u8 pad50[0x60 - 0x50];

    PropellerPart() : puppet(0) {}
};                                      /* 0x60 */

struct FlamePart {                      /* "Flame": a flame thrower; it hits what is in front of it while it burns */
    Puppet *puppet;
    s32 mark;
    b8 isBurning;                       /* 0x08 */
    u8 pad09[0x14 - 0x09];
    s16 effect[2];                      /* 0x14 */

    FlamePart() : puppet(0)
    {
        effect[0] = -1;
        effect[1] = -1;
    }
};                                      /* 0x18 */

/* What has come off the enemy and flies around: EnemyDebris with its constructor. */
struct LooseDebris : EnemyDebris {
    LooseDebris() throw();
    ~LooseDebris() throw();
};

/* An effect that goes on while it follows the enemy. */
struct EffectHandle {
    s16 id, number;                     /* -1, -1: none */

    EffectHandle() : id(-1), number(-1) {}
};

struct GroundEnemy {
    /* What option appearance_type and leave_type say. */
    enum Appearance {
        APPEARS_AT_ONCE = 0,            /* "none" */
        APPEARS_WITH_MOTION = 1,        /* "animseq" */
        APPEARS_WITH_JUMP = 2           /* "jump": from its place to landingPoint; not for leave_type */
    };

    /* The first letter of move_option, which is Japanese. */
    enum Movement {
        MOVEMENT_WALKS = 0,
        MOVEMENT_FLIES = 1,             /* above the ground, at the height `height` */
        MOVEMENT_FLOATS = 2             /* wherever it is: the ground does not matter */
    };

    Entity *entity;                     /* 0x04 */
    EnemyPart *part;                    /* 0x08: what the entity gives to others: it can take itself out of the stage */
    const EnemyConfig *config;          /* 0x0C: always the row "zak_gnd_nrm" */
    EnemyProfile *profile;              /* 0x10: its own copy if options have changed it */
    Puppet *puppet;                     /* 0x14 */
    const MotionTable *motions;         /* 0x18 */
    void *colors;                       /* 0x1C: the table of the changing colors, or 0 */
    simd::Octaword place;               /* 0x20: the name of the part of the mesh where it stands */
    NavTriangle **ambushTriangles;      /* 0x40: option AMBUSH_NAV: it wakes when the player is on one of them. Ends with 0. Or 0 */
    s32 ambushTriangleCount;            /* 0x44 */
    NavTriangle *triangle;              /* 0x48: where it began */
    NavWalker *walker;                  /* 0x4C: keeps it on the mesh; a member of the entity */
    simd::Vector landingPoint;          /* 0x50: the place "enemy_landing_point" of the stage */
    bool updatesUnseen;                 /* 0x60: moves on also where the stage is not drawn */
    s32 appearance;                     /* 0x64: Appearance */
    s32 leaving;                        /* 0x68: Appearance */
    s32 movement;                       /* 0x6C: Movement */
    GroundBehavior *behavior;           /* 0x70 */
    zak_gnd::Machine machine;           /* 0x74 */
    s32 logDepth;                       /* 0x80: how many events are being handled, for the log */
    f32 wantedHeight;                   /* 0x84: above the ground, for those that fly: where the entity was created */
    f32 height;                         /* 0x88: the present one; 0 for those that walk. Option FIT_HEIGHT sets it */
    f32 groundReach;                    /* 0x8C: 15: the ground is searched so far above and below it */
    bool followsGround;                 /* 0x90 */
    s32 unknown_94;                     /* 0x94: only set to 0 */
    u8 pad98[0x9C - 0x98];
    f32 throwDistance;                  /* 0x9C: how a hit throws it, for its power: worked out, but nothing reads them */
    f32 throwHeight;                    /* 0xA0 */
    f32 throwRotation;                  /* 0xA4 */
    f32 life;                           /* 0xA8 */
    f32 damage;                         /* 0xAC: the power of the last hit */
    s32 attackKind;                     /* 0xB0: EnemyPart: a producer or a boss tells it to attack */
    bool wasAlerted;                    /* 0xB4: somebody called encounter() since it became idle */
    bool usesSpecialAttack;             /* 0xB5: ATTACK_SP in place of ATTACK; only set while the enemy is held (EnemyInterface::hold) */
    bool flies;                         /* 0xB6: MOVEMENT_FLIES */
    f32 lostTime;                       /* 0xB8: seconds that enemies called "enemy_noname" stay far from the player */
    f32 dyingTime;                      /* 0xBC: seconds until it explodes after its last hit; counts on afterwards */
    f32 removalTime;                    /* 0xC0: seconds until the state Ghost takes it out of the stage */
    u8 padC4[0xD0 - 0xC4];
    simd::Octaword leader;              /* 0xD0: option LEADER: the name of the enemy that it follows, or empty */
    simd::Octaword root;                /* 0xF0: option ROOT_TAG: the points of a march begin with this name */
    simd::Octaword monkey;              /* 0x110: option MONKEY */
    simd::Octaword lateSound;           /* 0x130: command SE_D: a sound that begins after lateSoundTime */
    s32 unknown_150;                    /* 0x150: 1 with ROOT_TAG, 0 after a hit, 2 when a march woke from an ambush; read through getMemberCount */
    StagePoint **points;                /* 0x154: the way of a march */
    s32 pointCount;                     /* 0x158 */
    void *hanger;                       /* 0x15C: the rope below a flying enemy for a monkey, or 0 */
    EntityLink rider;                   /* 0x160: the monkey that hangs there */
    EntityLink player;                  /* 0x168: whom it looks at */
    EnemyMatrix target;                 /* 0x170: only the last row: the point of the player to aim at, nearest to the enemy */
    EnemyMatrix targetRoot;             /* 0x1B0: only the last row: the position of the player */
    s32 centerMark;                     /* 0x1F0: the mark in the middle of the model */
    f32 lateSoundTime;                  /* 0x1F4: seconds */
    u8 pad1F8[0x200 - 0x1F8];
    EnemyMatrix center;                 /* 0x200: of this mark, in the world */
    simd::Vector centerOffset;          /* 0x240: from the position to the center */
    void *generator;                    /* 0x250: who made it; is told when it is gone */
    void *listener;                     /* 0x254 */
    u8 pad258[0x260 - 0x258];
    simd::Vector scale;                 /* 0x260: of the model; w is 1. The puppet gets it times the global size in each frame */
    EffectHandle effect;                /* 0x270: commands EffectP and EffectR: moves with the model */
    s32 sound;                          /* 0x274: command SE_K: moves with the model */
    ClutAnimation blinking;             /* 0x278: the colors of the lights */
    ClutAnimation keyColors;            /* 0x2D0: and those of the key */
    u8 pad328[0x330 - 0x328];
    EnemyHit lastHit;                   /* 0x330 */
    HitHistory hits;                    /* 0x380 */
    ZenmaiPart keys[1];                 /* 0x610 */
    DrillPart drills[2];                /* 0x6E0 */
    u8 pad718[0x720 - 0x718];
    ScopePart scopes[1];                /* 0x720 */
    PunchPart punches[1];               /* 0x780 */
    PropellerPart propellers[3];        /* 0x790 */
    FlamePart flames[1];                /* 0x8B0 */
    LooseDebris debris;                 /* 0x8C8: also the part "finishblow" of the entity */

    GroundEnemy();
    virtual ~GroundEnemy() throw();
};                                      /* 0x8D0 */

} // namespace enemy

#endif
