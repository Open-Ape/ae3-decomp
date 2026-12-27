#ifndef GAME_ENEMIES_MANAGER_H
#define GAME_ENEMIES_MANAGER_H

/*
 * The manager of enemies: an object without a model that creates enemies while the player plays. EnemyEntity_create makes it
 * for the type "manager": an Entity of 0x160 bytes (EnemyEntity_manager) with the manager at 0x60.
 *
 * It creates its enemies at points of the stage: all points whose names begin with the same tag (option TAG). It takes the
 * one that is nearest to the player among those the camera sees now. What it creates, how often and how many at once stands
 * in its profile, a row of the table genprof.exdb (option GEN_PARAM). Without a profile it creates the type of the option
 * ENEMY by simpler rules.
 *
 * Other objects use its interface, which query("enemy_manager") returns. The camera enemy zak_kiz_cam lets a manager throw
 * enemies when it sees the player.
 */

#include "game/entity.h"
#include "game/entity/parts.h"
#include "game/enemies/settings.h"

/* How a new enemy enters the stage: the column generation_type of the profile, one Japanese character. A character that is none
 * of these gives -1, which does the same as ENTRANCE_PLACED. */
enum EnemyEntrance {
    ENTRANCE_PLACED = 0,    /* the character for "put": it gets no special option */
    ENTRANCE_MOTION = 1,    /* the character for "perform": it plays a motion when it appears ("animseq") */
    ENTRANCE_THROWN = 2     /* the character for "throw": it jumps to a target ("jump") */
};

/* A named point of the stage, with the lines of text that belong to it, such as "GEN_TARGET name". */
struct StagePoint {
    simd::Octaword name;
    simd::Vector position;              /* 0x20 */
    u8 pad30[0x54 - 0x30];
    s32 lineCount;                      /* 0x54 */
    u8 pad58[0x5C - 0x58];
    char (*lines)[32];                  /* 0x5C */
};

enum WarpEffectState {
    WARP_OFF = 0,
    WARP_OPENING = 1,       /* one second */
    WARP_OPEN = 2,
    WARP_CLOSING = 3        /* one second */
};

/* The light of a warp at the place where an enemy appears: a ring and a core. */
struct WarpEffect {
    u128 position;
    s32 state;              /* 0x10: WarpEffectState */
    f32 scale;              /* 0x14: 0 to 1 */
    f32 timer;              /* 0x18: seconds left of opening or closing */
    f32 openTime;           /* 0x1C: seconds left until it closes */
    s32 unknown_20;         /* 0x20 */
    s16 ring[2];            /* 0x24: the numbers of the running effect; -1: none */
    s16 core[2];            /* 0x28 */

    WarpEffect() : state(WARP_OFF), scale(0), timer(0), openTime(0), unknown_20(0)
    {
        ring[0] = -1;
        ring[1] = -1;
        core[0] = -1;
        core[1] = -1;
    }
};

/* sizeof is 0x30. */

struct EnemyManager;

/*
 * What other objects can do with a manager. query("enemy_manager") returns it; game/entity/parts.h describes the same object
 * for C as EnemyManagerPart. The manager also gives it to its enemies as their listener, and so knows them again.
 */
struct EnemyManagerInterface {
    EnemyManager *manager;

    virtual void setOptions(s32 count, const char *const *option);      /* 0x00 */
    virtual void start();                                               /* 0x04 */
    virtual void setEnabled(s32 on);                                    /* 0x08 */
    virtual s32 requestEnemy(const u128 *place, const u128 *target);    /* 0x0C */
    virtual void virtual_10();                                          /* 0x10 */
};

struct EnemyManager {
    Entity *entity;                     /* 0x00: the object that contains it */
    GeneratorProfile *profile;          /* 0x04: 0 without the option GEN_PARAM; see below */
    EnemyManagerInterface interface;    /* 0x08 */
    StagePoint **points;                /* 0x10: the points with the tag; 0 if there are none */
    s32 pointCount;                     /* 0x14 */
    f32 *pointPauses;                   /* 0x18: seconds until a point may be used again; not 0 only without a profile */
    WarpEffect *pointWarps;             /* 0x1C: the light at each point */
    WarpEffect requestWarp;             /* 0x20: the light of a manager without points, at the place of a request */
    simd::Octaword enemyType;           /* 0x50 */
    simd::Octaword triggerName;         /* 0x70: a switch of the stage; empty: none */
    u128 pointTag;                      /* 0x90: the names of its points begin with it; empty: it has no points */
    s32 entrance;                       /* 0xA0: EnemyEntrance */
    TriggerPart *trigger;               /* 0xA4: the manager creates enemies only while it is on; 0: always */
    u8 padA8[0xB0 - 0xA8];
    u128 place;                         /* 0xB0: where the next enemy starts */
    u128 target;                        /* 0xC0: where a thrown enemy lands */
    f32 timer;                          /* 0xD0: seconds until the next enemy; it runs only while a point is chosen */
    s32 livingBefore;                   /* 0xD4: how many of its enemies lived in the last frame */
    s32 livingMaximum;                  /* 0xD8 */
    s32 createdCount;                   /* 0xDC */
    f32 cycle;                          /* 0xE0: what timer begins with after each enemy */
    f32 pause;                          /* 0xE4: seconds without a new enemy after one is gone */
    s32 chosenPoint;                    /* 0xE8: the point for the next enemy; -1: none yet */
    u8 enabled;                         /* 0xEC: true at first */

    EnemyManager() throw();
    ~EnemyManager() throw();
    void initialize(Entity *owner);
    void *query(u128 part);
    void preDraw();
    void interact();
    void update();
    s32 countEnemies();
};

/* sizeof is 0xF0. EnemyManager_construct is its constructor. */

/*
 * What the manager does with the columns of its profile:
 *   generation_enemy   the type of the enemies
 *   generation_type    EnemyEntrance
 *   generation_cycle   seconds from one enemy to the next
 *   lottery_cycle      seconds without a new enemy after one is gone
 *   enemy_max          how many of its enemies may live at the same time
 *   endless_flag       0: it creates one single enemy
 *   warp_flag          not 0: the light of a warp opens before the enemy comes
 *   drop_range         a thrown enemy lands this far from the target point
 *   landing_range      a thrown enemy gets it as its option FIT_HEIGHT
 * It does not use the others: alert_range, jump_stride, enemy_min and the probabilities.
 */

#endif
