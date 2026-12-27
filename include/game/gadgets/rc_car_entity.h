#ifndef GAME_GADGETS_RC_CAR_ENTITY_H
#define GAME_GADGETS_RC_CAR_ENTITY_H

/*
 * The RC Car on the ground. The remote control in the player's hand makes it and steers it (RCCarRemote,
 * include/game/gadgets/rc_car.h); src/game/gadgets/rc_car.cpp has the functions of both. The name RCCar is the original one.
 */

#include "game/gadgets/gadget.h"

struct RCCarRemote;
struct RCCarEntity;

/*
 * Where the car is and how it moves: the same object as the player's Mover (game/player/mover.h), with the angles as a Heading
 * and with positions, sizes and speeds as single tweens. Mover_update moves all of it on by one frame, Mover_makeMatrix
 * calculates the matrix.
 */
struct Placement {
    VectorTween position;           /* 0x000: along the ground */
    Tween height;                   /* 0x040 */
    u8 unknown_058[0x78];
    Heading heading;                /* 0x0D0 */
    VectorTween size;               /* 0x190: of the model, 1 is normal */
    Tween sizeY;                    /* 0x1D0 */
    VectorTween velocity;           /* 0x1F0: along the ground, units per second */
    Tween velocityY;                /* 0x230 */
    u8 unknown_248[8];
    u128 pivot;                     /* 0x250: the point of the model around which it turns */
    u128 offset;                    /* 0x260 */
    Matrix matrix;                  /* 0x270: of the model */
    Matrix *source;                 /* 0x2B0: if it is not 0 the place is taken from here once */
    u8 unknown_2B4[0x1C];

    Placement();
    Mover *mover() { return (Mover *)this; }
} __attribute__((aligned(16)));     /* 0x2D0 */

/* What other objects get when they ask the car for its part "rccar". Monkeys do (rcCar_getActionGroup): for a fast car they use
 * another distance of sight than for a slow one, and close by they probably notice it without seeing it. */
struct RCCarPart {
    u8 unknown_04[0x1C];
    RCCarEntity *car;               /* 0x20 */

    RCCarPart(RCCarEntity *owner) : car(owner) {}
    inline virtual s32 isFast();    /* 0x00: the car drives with at least half of its greatest speed */
    inline virtual void remove();   /* 0x04: takes the car away without an explosion; no caller found */
} __attribute__((aligned(16)));

/* The same for the part "force", by which platforms carry what is on them. */
struct RCCarForcePart {
    RCCarEntity *car;               /* 0x04 */

    inline virtual void moveBy(const Matrix *move);     /* 0x00: callers hand over a number too, unused here */
};

/* A sphere that is nowhere yet. */
struct EmptySphere : HitSphere {
    EmptySphere()
    {
        center = 0;
        radius = 0.0f;
    }
};

/* What the ground is made of: a row of a table. */
struct Surface {
    simd::Octaword name;            /* 0x00: "water" */
    u8 unknown_20[0x20];
    simd::Octaword effect;          /* 0x40: what flies up behind a car on it; empty for nothing */
};

enum RCCarKind {
    RCCAR_KIND_2 = 2,               /* the fastest one: 115 units per second; 0 and 1 drive 84 */
    RCCAR_KIND_3 = 3                /* the slowest one: 60; its explosion is another one, with the sound of a shot */
};

/*
 * The car. It drives only while the remote control is in the player's hand and the right stick is pushed, and explodes when it
 * is hit, falls into water or comes to another dangerous place.
 */
struct RCCarEntity : Entity {
    RCCarRemote *remote;            /* 0x058 */
    RCCarPart part;                 /* 0x060: given out by query as "rccar" */
    GadgetModel model;                    /* 0x090 */
    Placement place;                /* 0x0D0 */
    u128 wanted;                    /* 0x3A0: where the right stick points to in the world */
    u128 groundNormal;              /* 0x3B0 */
    EmptySphere body;               /* 0x3C0: what it rams with */
    s64 serial;                     /* 0x3E0: of its hits */
    s32 carKind;                    /* 0x3E8: RCCarKind, also 0 and 1 */
    f32 time;                       /* 0x3EC: seconds since it was made */
    s32 stunUpdates;                /* 0x3F0: for so long it does not drive after it has hit something */
    s32 updatesToHit;               /* 0x3F4: until it rams again */
    bool ramming;                   /* 0x3F8: hits what it touches: while it is driven */
    bool visible;                   /* 0x3F9 */
    bool motorRuns;                 /* 0x3FA: its sound is on */
    bool airborne;                  /* 0x3FB */
    bool pushed;                    /* 0x3FC: moving ground carried it in this frame: no trail */
    const Surface *surface;         /* 0x400: under it, 0 in the air */
    EffectHandle trail;             /* 0x404: "fx_pl_com_rcc_trail" */
    Vector trailPosition;           /* 0x410 */
    u128 trailDirection;            /* 0x420 */
    s32 fast;                       /* 0x430: see RCCarPart::isFast; only drive changes it */
    RCCarForcePart force;           /* 0x434: given out by query as "force" */

    inline RCCarEntity(RCCarRemote *owner, const simd::Octaword &name, u128 start, u128 direction) NOT_INLINED;
    inline virtual ~RCCarEntity() throw();
    virtual void *query(u128 part);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();

    void moveBy(const Matrix *move);
    void drive();
    void coast();
    void destroy(bool explodes);
    void ram();
    void updateGround(u128 *step);
    void slideAlongWalls(u128 *step);
    void playMotor();
    void stopMotor(bool audible);
};                                  /* 0x440 */

extern "C" {
/* The kind of car that is chosen in the menu: PlayerStatus::car, saved as "rccar_type". */
extern s32 D_006499AC;
/* The name of the model for that kind of car and the hero who is played. */
const simd::Octaword *playerCar_getModelName();
/* Shortens a step so that it does not lead through a wall: a sphere at an offset from the place is tested. */
s32 Mover_collideWithWalls(Placement *, u128 *step, u128 offset, f32 radius);
}

/* The rest of this file is the functions that the original had inside the classes. */

/* The end of the car: its effect and its model are removed. */
inline RCCarEntity::~RCCarEntity() throw()
{
    EffectHandle_remove(&trail);
}

/* A new car at a place, with 30 units per second in the direction. The kind is the one that is chosen now. */
inline RCCarEntity::RCCarEntity(RCCarRemote *owner, const simd::Octaword &name, u128 start, u128 direction)
    : Entity("RCCar", sizeof(RCCarEntity), name, ENTITY_PLAYER), remote(owner), part(this), time(0.0f), stunUpdates(0),
      updatesToHit(0), ramming(false), motorRuns(false), airborne(true), pushed(false), surface(0), fast(0)
{
    carKind = D_006499AC;
    force.car = this;
    Vector up = unitY();
    groundNormal = (u128)up;

    const simd::Octaword *modelName = playerCar_getModelName();
    ModelNode_load(&model, modelName, modelName, 1);
    visible = true;

    HOLD_TWEEN(place.position, withY(start, 0.0f));
    f32 height = simd_getY(start);
    HOLD_TWEEN(place.height, height);
    Heading_set(&place.heading.direction, direction);
    Vector speed = scale((Vector)direction, 30.0f);
    u128 velocity = (u128)speed;
    HOLD_TWEEN(place.velocity, withY(velocity, 0.0f));
    f32 speedUp = simd_getY(velocity);
    HOLD_TWEEN(place.velocityY, speedUp);
}

inline s32 RCCarPart::isFast()
{
    return car->fast;
}

inline void RCCarPart::remove()
{
    car->destroy(false);
}

inline void RCCarForcePart::moveBy(const Matrix *move)
{
    car->moveBy(move);
}

#endif
