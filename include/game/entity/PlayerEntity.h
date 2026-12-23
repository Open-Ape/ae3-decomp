#ifndef GAME_ENTITY_PLAYERENTITY_H
#define GAME_ENTITY_PLAYERENTITY_H

#include "game/entity.h"

struct PlayerEntity;

struct PlayerMatrix {
    u128 x, y, z, w;
    PlayerMatrix();
};

/* A rotation and a matrix on their way from one value to another. */
struct PlayerTrack {
    f32 time;
    u128 value, start, end;     /* quaternions */
    PlayerMatrix matrix;
    s32 curve;

    PlayerTrack();
    void clear();
};

/* "bar_interface" */
struct PlayerBar {
    PlayerTrack track;
    bool active, pending;
    f32 delay, speed;

    PlayerBar();
};

/* "iZone" */
struct PlayerZone {
    bool active;
    u128 from, to;              /* quaternions */
    PlayerMatrix matrix;

    PlayerZone();
};

/* "item_chatcher" */
struct PlayerItemCatcher {
    void **methods;
    PlayerEntity *owner;

    PlayerItemCatcher(PlayerEntity *player);
};

/* "force" */
struct PlayerForce {
    void **methods;
    PlayerEntity *owner;

    PlayerForce(PlayerEntity *player);
};

/* "iHanger", and behind it "iRope" */
struct PlayerHanger {
    void **methods;
    u8 pad4[0x14];
    u8 rope[0x30];

    PlayerHanger();
};

/* "iDashBall" */
struct PlayerDashBall {
    s32 first, count;
    s32 entries[32];

    void clear();
};

/* The player as an object of the game world. The player's own code is in the object at motion; query gives out its parts
 * under the names in quotes. */
struct PlayerEntity : Entity {
    void *motion;                   /* 0x58 */
    void *player;                   /* 0x5C: "player", a part of motion */
    void *mainPlayer;               /* 0x60: "main_player", a part of motion */
    PlayerItemCatcher itemCatcher;  /* 0x64 */
    PlayerBar bar;                  /* 0x70 */
    PlayerZone zone;                /* 0x110 */
    PlayerForce force;              /* 0x180 */
    PlayerHanger hanger;            /* 0x188 */
    PlayerDashBall dashBall;        /* 0x1D0 */
    s32 heroSwitch;                 /* 0x258: "iHeroSwitch" */

    PlayerEntity(const simd::Octaword &name);
    virtual ~PlayerEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};                                  /* 0x260 */

#endif
