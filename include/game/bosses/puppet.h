#ifndef GAME_BOSSES_PUPPET_H
#define GAME_BOSSES_PUPPET_H

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/boss_base.h"

/* One motion of a puppet. Each boss has a table of them; the names in it are what the code of the boss plays. */
struct boss_Motion {
    const char *name;       /* 0x00: name within the table: "wait", "jump" */
    const char *path;       /* 0x04: name of the motion in the library of all motions: "bos_blu_drive1_a_m" */
    const char *next;       /* 0x08: name of the motion that follows; "" for the next row; 0 to stand still at the end */
    u8 looped;              /* 0x0C */
    u8 pad0D[3];
};

/* The object that a puppet calls when a motion comes to its end. */
struct boss_PuppetListener {
    bool played;            /* 0x04: set at the end of the motion, cleared by the next update */

    virtual void virtual_00();
    virtual void onMotionEnd(); /* 0x04 */
    virtual void virtual_08();
    virtual void virtual_0C();
};

/* What a puppet does with the slots of its animator. */
enum boss_PuppetPhase {
    PUPPET_SINGLE = 0,      /* one motion; the base class turns it to the next one */
    PUPPET_TO_PAIR = 1,     /* from the single motion over to the pair in slots 0 and 1 */
    PUPPET_PAIR = 2,        /* two motions together: slot 1 counts with the weight pairWeight, slot 0 with the rest */
    PUPPET_FROM_PAIR = 3    /* from the pair over to the single motion in slot 2 */
};

/* Where a puppet gets its matrix from. */
enum boss_PuppetPlacement {
    PUPPET_BY_MATRIX = 0,   /* from matrix, which boss_bossBase_placeModels writes */
    PUPPET_BY_DIRECTION = 1 /* from position, direction and scale */
};

/*
 * A model with a skeleton that plays motions by the names of a table. All bosses are such puppets: boss_bossBase has one
 * in its field model and calls boss_Puppet_update and boss_Puppet_placeModel in every frame. Constructors of the bosses
 * create it. The first 0x180 bytes belong to the base class, which Puppet_construct_base constructs. 0x1F0 bytes.
 */
struct boss_Puppet {
    u8 pad00[0x10];
    boss_PuppetListener *listener; /* 0x10: points to motionEnd below */
    u8 pad14[8];
    SceneryModel *model;    /* 0x1C */
    u8 pad20[0x40 - 0x20];
    u128 position;          /* 0x40 */
    u128 direction;         /* 0x50 */
    u8 pad60[0x80 - 0x60];
    u128 scale;             /* 0x80 */
    u8 pad90[0xF0 - 0x90];
    u8 looped;              /* 0xF0: of the motion that plays */
    u8 padF1[7];
    f32 rate;               /* 0xF8: speed of the motions, 1 is normal */
    struct {
        s32 motion;         /* number in the library */
        f32 time;           /* seconds */
    } slots[2];             /* 0xFC: for PUPPET_SINGLE: the motion that plays, and the next one */
    u8 pad10C[0x114 - 0x10C];
    f32 fadeSeconds;        /* 0x114: how long boss_Puppet_fadeTo takes */
    f32 fadeRate;           /* 0x118: part of the change from one motion to the other that is done in one frame */
    u8 pad11C;
    bool paused;            /* 0x11D */
    u8 pad11E[0x176 - 0x11E];
    bool unknown_176;       /* 0x176: false for all puppets */
    u8 pad177[0x180 - 0x177];
    WorldMatrix matrix;     /* 0x180 */
    boss_PuppetListener motionEnd; /* 0x1C0 */
    s32 phase;              /* 0x1C8: boss_PuppetPhase */
    s32 placement;          /* 0x1CC: boss_PuppetPlacement */
    f32 pairWeight;         /* 0x1D0: 0 to 1, written by the boss: how far it leans, how fast it walks */
    const boss_Motion *motions; /* 0x1D4 */
    s32 motionCount;        /* 0x1D8 */
    s32 row;                /* 0x1DC: the row of motions that plays */
    s32 playedMotion;       /* 0x1E0: number in the library of the motion that came to its end last */
};

/* The puppet of a boss, or 0. */
static inline boss_Puppet *puppetOf(const boss_bossBase *object) { return (boss_Puppet *)object->model; }

/* The animator, which holds the skeleton and three slots for motions, stands at 0xFC of every model with a skeleton. */
static inline void *boss_Puppet_animatorOf(const boss_Puppet *self) { return *(void **)((u8 *)self->model + 0xFC); }

extern "C" {
void boss_Puppet_constructAt(boss_Puppet *self, void *owner, u128 position, u128 direction, const simd::Octaword *name,
                             const boss_Motion *motions, s32 motionCount);
void boss_Puppet_construct(boss_Puppet *self, void *owner, const simd::Octaword *name, const boss_Motion *motions,
                           s32 motionCount);
void boss_Puppet_init(boss_Puppet *self);
void boss_Puppet_placeModel(boss_Puppet *self);
void boss_Puppet_update(boss_Puppet *self);
/* Whether the motion with this name, or any for 0, came to its end in this frame. */
bool boss_Puppet_hasPlayed(boss_Puppet *self, const char *name);

/* Play a motion from its beginning: by its name or by the row of the table. */
void boss_Puppet_play(boss_Puppet *self, const char *name);
void boss_Puppet_playRow(boss_Puppet *self, s32 row);
/* Two motions together, mixed by pairWeight; and from there back to a single one. */
void boss_Puppet_playPair(boss_Puppet *self, const char *first, const char *second);
void boss_Puppet_fadeTo(boss_Puppet *self, const char *name);

const char *boss_Puppet_nameMotion(boss_Puppet *self, s32 motion);
s32 boss_Puppet_findMotion(boss_Puppet *self, const char *name) throw();
const char *boss_Puppet_findMotionPath(boss_Puppet *self, const char *name);
s32 boss_Puppet_findRow(boss_Puppet *self, const char *name);
const char *boss_Puppet_findNextMotion(boss_Puppet *self, const char *name);
const char *boss_Puppet_getMotionPath(boss_Puppet *self, s32 row);
const char *boss_Puppet_getNextMotion(boss_Puppet *self, s32 row);
const char *boss_Puppet_getMotionName(boss_Puppet *self, s32 row);
const char *boss_Puppet_getCurrentMotion(boss_Puppet *self);
const char *boss_Puppet_getRowName(boss_Puppet *self, s32 row) throw();

s32 boss_Puppet_findNode(boss_Puppet *self, const char *node);
WorldMatrix boss_Puppet_getMatrix(const boss_Puppet *self);
/* The matrix of a node of the skeleton: in the world, or relative to the model. */
WorldMatrix boss_Puppet_getNodeMatrix(boss_Puppet *self, const char *node);
WorldMatrix boss_Puppet_copyNodeInModel(boss_Puppet *self, const char *node);
WorldMatrix boss_Puppet_copyNodeInModelAt(boss_Puppet *self, s32 node);

/* The slots of the animator: time and length in seconds, number and name of the motion (-1: none), weight 0 to 1. */
f32 boss_Puppet_getTime(boss_Puppet *self, s32 slot);
f32 boss_Puppet_setTime(boss_Puppet *self, s32 slot, f32 time);
f32 boss_Puppet_getLength(boss_Puppet *self, s32 slot);
s32 boss_Puppet_getMotion(boss_Puppet *self, s32 slot);
const char *boss_Puppet_getMotionText(boss_Puppet *self, s32 slot);
f32 boss_Puppet_getWeight(boss_Puppet *self, s32 slot);

void *boss_Puppet_getAnimator(boss_Puppet *self);
SceneryModel *boss_Puppet_getModel(boss_Puppet *self);
}

#endif
