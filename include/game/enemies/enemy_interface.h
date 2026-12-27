#ifndef GAME_ENEMIES_ENEMY_INTERFACE_H
#define GAME_ENEMIES_ENEMY_INTERFACE_H

/*
 * What the enemies have in common towards other objects: the parts that an entity returns from query("enemy") and query("generator"), and
 * the reference to another object.
 */
#include "game/entity.h"

struct EntityHandle;
struct Puppet;

extern "C" {
void EntityHandle_constructOrEmpty(EntityHandle *self, Entity *object) throw();
void EntityHandle_copy_construct(EntityHandle *self, const EntityHandle *other) throw();
void EntityHandle_destruct(EntityHandle *self) throw();
void EntityHandle_assign(EntityHandle *self, Entity *object) throw();
}

/* A counted reference to an object that may go away meanwhile. */
struct EntityHandle {
    Entity *object;
    s32 generation;         /* of the table of all objects: an older one makes the handle invalid */

    EntityHandle(Entity *target) throw() { EntityHandle_constructOrEmpty(this, target); }
    EntityHandle(const EntityHandle &other) throw() { EntityHandle_copy_construct(this, &other); }
    ~EntityHandle() throw() { EntityHandle_destruct(this); }
};

/* An option of an enemy or of a producer: name and value, both as texts: { "GEN_PARAM", "gen_zak_gnd_nrm" }. */
struct EnemyOption {
    const char *name;
    const char *value;
};

/*
 * "enemy": how the producers, the stages and the bosses create an enemy, watch it and take it away again. First setOptions, setGenerator and
 * setListener, then start. The same functions stand in EnemyPart of game/entity/parts.h, for those who only call them.
 */
struct EnemyInterface {
    virtual s32 getReturnCode() = 0;                                    /* 0x00: always 0; nobody reads it */
    virtual const simd::Octaword *getType() = 0;                        /* 0x04 */
    virtual void setOptions(s32 count, const EnemyOption *options) = 0; /* 0x08 */
    virtual void setGenerator(void *generator) = 0;                     /* 0x0C: is told when the enemy is gone */
    virtual void setListener(void *listener) = 0;                       /* 0x10 */
    virtual void *getListener() = 0;                                    /* 0x14 */
    virtual void attack(s32 kind) = 0;                                  /* 0x18: a producer lets the next enemy out */
    virtual void start() = 0;                                           /* 0x1C */
    virtual void remove(bool kill) = 0;                                 /* 0x20 */
    virtual void hold(bool held) = 0;                                   /* 0x24 */
    virtual bool isHeld() = 0;                                          /* 0x28 */
    virtual Puppet *getPuppet() = 0;                             /* 0x2C */
    virtual const simd::Octaword *getPlace() = 0;                       /* 0x30: the part of the stage where it stands */
    virtual void encounter() = 0;                                       /* 0x34: the enemy is to notice the player */
    virtual void *getMembers(s32 *count) = 0;                           /* 0x38 */
    virtual s32 getMemberCount() = 0;                                   /* 0x3C */
    virtual bool skipAppearance() { return false; }                     /* 0x40: true if it did */
};

/* "generator": what lets other enemies come out. */
struct GeneratorInterface {
    virtual void setOptions(s32 count, const EnemyOption *options) = 0; /* 0x00 */
    virtual void removeOne() = 0;       /* 0x04: one of its enemies is gone */
    virtual s32 getCount() = 0;         /* 0x08: how many of its enemies live */
    virtual void make(s32 count) = 0;   /* 0x0C: asks for the next ones, unless some are under way */
    virtual void makeNow(s32 count) = 0; /* 0x10: the same as make */
    virtual void setListener(void *listener) = 0; /* 0x14: is told when the enemies come out */
};

#endif
